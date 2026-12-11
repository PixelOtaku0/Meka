#include <span>
#include <utility>
#include <limits>

#include <utils.hpp>
#include <graphics/buffers.hpp>
#include <graphics/state.hpp>

#include <glad/glad.h>

namespace mk {

    namespace {

        GLenum ToGLUsage(BufferUsage usage) {
            switch (usage) {
            case BufferUsage::STATIC:  return GL_STATIC_DRAW;
            case BufferUsage::DYNAMIC: return GL_DYNAMIC_DRAW;
            case BufferUsage::STREAM:  return GL_STREAM_DRAW;
            default:
                MK_ASSERT(0, "Buffer", "Invalid usage passed to ToGLUsage(...)");
                return GL_STATIC_DRAW;
            }
        }

        GLenum ToGLAccess(BufferAccess access) {
            switch (access) {
            case BufferAccess::READ:  return GL_READ_ONLY;
            case BufferAccess::WRITE: return GL_WRITE_ONLY;
            default:
                MK_ASSERT(0, "Buffer", "Invalid access passed to ToGLAccess(...)");
                return GL_READ_ONLY;
            }
        }

        bool FitsGLSize(u64 size) {
            return size <= static_cast<u64>(std::numeric_limits<GLsizeiptr>::max());
        }

        // Buffer data operations in OpenGL 4.3 are target-based. Use the copy
        // targets so allocation/mapping/readback doesn't disturb ARRAY_BUFFER,
        // ELEMENT_ARRAY_BUFFER, or SHADER_STORAGE_BUFFER bindings.
        GLint GetCopyWriteBinding() {
            GLint previous = 0;
            glGetIntegerv(GL_COPY_WRITE_BUFFER_BINDING, &previous);
            return previous;
        }

        GLint GetCopyReadBinding() {
            GLint previous = 0;
            glGetIntegerv(GL_COPY_READ_BUFFER_BINDING, &previous);
            return previous;
        }

        void RestoreCopyWriteBinding(GLint previous) {
            glBindBuffer(GL_COPY_WRITE_BUFFER, static_cast<GLuint>(previous));
        }

        void RestoreCopyReadBinding(GLint previous) {
            glBindBuffer(GL_COPY_READ_BUFFER, static_cast<GLuint>(previous));
        }

    } // namespace

    Buffer::~Buffer() {
        destroy();
    }

    Buffer::Buffer(Buffer&& other) noexcept {
        m_handle = std::exchange(other.m_handle, 0);
        m_target = std::exchange(other.m_target, 0);
        m_size = std::exchange(other.m_size, 0);
        m_usage = std::exchange(other.m_usage, BufferUsage::STATIC);
    }

    Buffer& Buffer::operator=(Buffer&& other) noexcept {
        if (this != &other) {
            destroy();

            m_handle = std::exchange(other.m_handle, 0);
            m_target = std::exchange(other.m_target, 0);
            m_size = std::exchange(other.m_size, 0);
            m_usage = std::exchange(other.m_usage, BufferUsage::STATIC);
        }
        return *this;
    }

    void Buffer::free() {
        if (m_handle == 0)
            return;

        const GLint previous = GetCopyWriteBinding();
        glBindBuffer(GL_COPY_WRITE_BUFFER, m_handle);
        glBufferData(GL_COPY_WRITE_BUFFER, 0, nullptr, ToGLUsage(m_usage));
        RestoreCopyWriteBinding(previous);

        m_size = 0;
    }

    void Buffer::destroy() {
        if (m_handle == 0)
            return;

        // Clear our state-cache entry before deleting a currently tracked
        // generic VBO or the currently tracked VAO element buffer.
        if (m_target == GL_ARRAY_BUFFER) {
            const auto bound = getBoundVertexBuffer();
            if (bound && static_cast<const Buffer*>(bound.get()) == this)
                unbindVertexBuffer();
        }
        else if (m_target == GL_ELEMENT_ARRAY_BUFFER) {
            const auto bound = getBoundIndexBuffer();
            if (bound && static_cast<const Buffer*>(bound.get()) == this)
                unbindIndexBuffer();
        }

        glDeleteBuffers(1, &m_handle);
        m_handle = 0;
        m_target = 0;
        m_size = 0;
        m_usage = BufferUsage::STATIC;
    }

    void Buffer::setData(const void* data, u64 size, u64 offset) {
        if (m_handle == 0) {
            MK_ASSERT(0, "Buffer", "Cannot upload data to an unallocated buffer");
            return;
        }
        if (offset > m_size || size > (m_size - offset)) {
            MK_ASSERT(0, "Buffer", "Buffer upload range is out of bounds (offset={}, size={}, capacity={})", offset, size, m_size);
            return;
        }
        if (size == 0)
            return;
        if (!data || !FitsGLSize(size) || offset > static_cast<u64>(std::numeric_limits<GLintptr>::max())) {
            MK_ASSERT(0, "Buffer", "Invalid buffer upload arguments or range exceeds OpenGL limits");
            return;
        }

        const GLint previous = GetCopyWriteBinding();
        glBindBuffer(GL_COPY_WRITE_BUFFER, m_handle);
        glBufferSubData(GL_COPY_WRITE_BUFFER,
                        static_cast<GLintptr>(offset),
                        static_cast<GLsizeiptr>(size),
                        data);
        RestoreCopyWriteBinding(previous);
    }

    void* Buffer::map(BufferAccess access) {
        if (m_handle == 0 || m_size == 0) {
            MK_ASSERT(0, "Buffer", "Cannot map an unallocated or empty buffer");
            return nullptr;
        }

        const GLint previous = GetCopyWriteBinding();
        glBindBuffer(GL_COPY_WRITE_BUFFER, m_handle);
        void* result = glMapBuffer(GL_COPY_WRITE_BUFFER, ToGLAccess(access));
        RestoreCopyWriteBinding(previous);
        return result;
    }

    void Buffer::unmap() {
        if (m_handle == 0)
            return;

        const GLint previous = GetCopyWriteBinding();
        glBindBuffer(GL_COPY_WRITE_BUFFER, m_handle);
        const GLboolean valid = glUnmapBuffer(GL_COPY_WRITE_BUFFER);
        RestoreCopyWriteBinding(previous);

        MK_ASSERT(valid == GL_TRUE, "Buffer", "Buffer data became invalid while it was mapped");
    }

    void Buffer::_setup(u32 target, u64 size, BufferUsage usage) {
        _setup(target, nullptr, size, usage);
    }

    void Buffer::_setup(u32 target, const void* data, u64 size, BufferUsage usage) {
        if (!FitsGLSize(size)) {
            MK_ASSERT(0, "Buffer", "Requested buffer size exceeds the OpenGL GLsizeiptr limit");
            return;
        }

        // Reuse an existing buffer name when reallocating. This preserves VAO
        // references to an IndexBuffer and binding-point references to an SSBO.
        if (m_handle != 0 && m_target != target) {
            MK_ASSERT(0, "Buffer", "A buffer object cannot be reallocated with a different target type");
            return;
        }

        if (m_handle == 0)
            glGenBuffers(1, &m_handle);

        m_target = target;
        m_size = size;
        m_usage = usage;

        const GLint previous = GetCopyWriteBinding();
        glBindBuffer(GL_COPY_WRITE_BUFFER, m_handle);
        glBufferData(GL_COPY_WRITE_BUFFER, static_cast<GLsizeiptr>(size), data, ToGLUsage(usage));
        RestoreCopyWriteBinding(previous);
    }

    Ref<VertexBuffer> VertexBuffer::create() {
        return std::shared_ptr<VertexBuffer>(new VertexBuffer);
    }

    void VertexBuffer::alloc(u64 size, BufferUsage usage) {
        _setup(GL_ARRAY_BUFFER, size, usage);
    }

    void VertexBuffer::alloc(const void* data, u64 size, BufferUsage usage) {
        _setup(GL_ARRAY_BUFFER, data, size, usage);
    }

    Ref<IndexBuffer> IndexBuffer::create() {
        return std::shared_ptr<IndexBuffer>(new IndexBuffer);
    }

    void IndexBuffer::alloc(u64 size, BufferUsage usage) {
        _setup(GL_ELEMENT_ARRAY_BUFFER, size, usage);
    }

    void IndexBuffer::alloc(const void* data, u64 size, BufferUsage usage) {
        _setup(GL_ELEMENT_ARRAY_BUFFER, data, size, usage);
    }

    Ref<StorageBuffer> StorageBuffer::create() {
        return std::shared_ptr<StorageBuffer>(new StorageBuffer);
    }

    void StorageBuffer::alloc(u64 size, BufferUsage usage) {
        _setup(GL_SHADER_STORAGE_BUFFER, size, usage);
    }

    void StorageBuffer::alloc(const void* data, u64 size, BufferUsage usage) {
        _setup(GL_SHADER_STORAGE_BUFFER, data, size, usage);
    }

    void StorageBuffer::bindBase(u32 binding) {
        if (m_handle == 0) {
            MK_ASSERT(0, "StorageBuffer", "Cannot bind an unallocated storage buffer");
            return;
        }
        glBindBufferBase(GL_SHADER_STORAGE_BUFFER, binding, m_handle);
    }

    void StorageBuffer::bindRange(u32 binding, i32 offset, u64 size) {
        if (m_handle == 0 || offset < 0 || size == 0 ||
            static_cast<u64>(offset) > m_size || size > (m_size - static_cast<u64>(offset)) ||
            !FitsGLSize(size)) {
            MK_ASSERT(0, "StorageBuffer", "Invalid storage-buffer range");
            return;
        }

        GLint alignment = 0;
        glGetIntegerv(GL_SHADER_STORAGE_BUFFER_OFFSET_ALIGNMENT, &alignment);
        if (alignment > 0 && (offset % alignment) != 0) {
            MK_ASSERT(0, "StorageBuffer", "SSBO range offset must be aligned to {} bytes", alignment);
            return;
        }

        glBindBufferRange(GL_SHADER_STORAGE_BUFFER,
                          binding,
                          m_handle,
                          static_cast<GLintptr>(offset),
                          static_cast<GLsizeiptr>(size));
    }

    void StorageBuffer::clear(u32 internalFormat, u32 format, u32 type, const void* data) {
        if (m_handle == 0) {
            MK_ASSERT(0, "StorageBuffer", "Cannot clear an unallocated storage buffer");
            return;
        }

        const GLint previous = GetCopyWriteBinding();
        glBindBuffer(GL_COPY_WRITE_BUFFER, m_handle);
        glClearBufferData(GL_COPY_WRITE_BUFFER, internalFormat, format, type, data);
        RestoreCopyWriteBinding(previous);
    }

    void StorageBuffer::getData(void* data, u64 size, u64 offset) {
        if (m_handle == 0 || offset > m_size || size > (m_size - offset) || !FitsGLSize(size) || offset > static_cast<u64>(std::numeric_limits<GLintptr>::max())) {
            MK_ASSERT(0, "StorageBuffer", "Invalid storage-buffer readback range");
            return;
        }
        if (size == 0) {
            MK_WARN("StorageBuffer", "Attempting to retrieve 0 bytes from a StorageBuffer (This may be a mistake but the application will not crash)");
            return;
        }
        if (!data) {
            MK_ASSERT(0, "StorageBuffer", "Destination pointer cannot be null for a non-empty readback");
            return;
        }

        const GLint previous = GetCopyReadBinding();
        glBindBuffer(GL_COPY_READ_BUFFER, m_handle);
        glGetBufferSubData(GL_COPY_READ_BUFFER, static_cast<GLintptr>(offset), static_cast<GLsizeiptr>(size), data);
        RestoreCopyReadBinding(previous);
    }

} // namespace mk
