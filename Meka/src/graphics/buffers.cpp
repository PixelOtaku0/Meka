
#include <span>
#include <utility>

#include <utils.hpp>
#include <graphics/buffers.hpp>

#include <glad/glad.h>

namespace mk {

    static GLenum ToGLUsage(BufferUsage usage) {
        switch (usage) {
            case BufferUsage::STATIC : return GL_STATIC_DRAW; break;
            case BufferUsage::DYNAMIC: return GL_DYNAMIC_DRAW; break;
            case BufferUsage::STREAM : return GL_STREAM_DRAW; break;
        }

        MK_ASSERT(0, "Buffer", "Invalid usage provided into 'ToGLUsage(...)'");
        return 0;
    }

    static GLenum ToGLAccess(BufferAccess access) {
        switch (access) {
            case BufferAccess::READ: return GL_READ_ONLY; break;
            case BufferAccess::WRITE: return GL_WRITE_ONLY; break;
        }

        MK_ASSERT(0, "Buffer", "Invalid usage provided into 'ToGLAccess(...)'");
        return 0;
    }
    
    Buffer::~Buffer() {
        destroy();
    }
    Buffer::Buffer(Buffer&& other) noexcept {

        m_handle    = std::exchange(other.m_handle, 0);
        m_target    = std::exchange(other.m_target, 0);
        m_size      = std::exchange(other.m_size, 0);
        m_usage     = std::exchange(other.m_usage, BufferUsage::STATIC);
    }
    Buffer& Buffer::operator=(Buffer&& other) noexcept {

        if (this != &other) {
            destroy();
            
            m_handle    = std::exchange(other.m_handle, 0);
            m_target    = std::exchange(other.m_target, 0);
            m_size      = std::exchange(other.m_size, 0);
            m_usage     = std::exchange(other.m_usage, BufferUsage::STATIC);
        }
        return (*this);
    }

    void Buffer::destroy() {
        if (m_handle) {
            glDeleteBuffers(1, &m_handle);
            
            m_handle = 0;
            m_target = 0;
            m_size = 0;
        }
    }

    void Buffer::bind() {
        glBindBuffer(m_target, m_handle);
    }
    void Buffer::unbind() {
        glBindBuffer(m_target, 0);
    }

    void Buffer::setData(const void* data, u64 size, u64 offset) {
        glNamedBufferSubData(m_handle, static_cast<GLintptr>(offset), static_cast<GLsizeiptr>(size), data);
    }

    void* Buffer::map(BufferAccess access) {
        return glMapNamedBuffer(m_handle, ToGLAccess(access));
    }
    void Buffer::unmap() {
        glUnmapBuffer(m_handle);
    }

    void Buffer::_setup(u32 target, u64 size, BufferUsage usage) {
        destroy();

        m_target = target;
        m_size = size;
        m_usage = usage;

        glCreateBuffers(1, &m_handle);
        glNamedBufferData(m_handle, static_cast<GLsizeiptr>(size), nullptr, ToGLUsage(usage));
    }
    void Buffer::_setup(u32 target, const void* data, u64 size, BufferUsage usage) {
        destroy();

        m_target = target;
        m_size = size;
        m_usage = usage;

        glCreateBuffers(1, &m_handle);
        glNamedBufferData(m_handle, static_cast<GLsizeiptr>(size), data, ToGLUsage(usage));
    }



    
    void VertexBuffer::create(u64 size, BufferUsage usage) {
        _setup(GL_ARRAY_BUFFER, size, usage);
    }
    void VertexBuffer::create(const void* data, u64 size, BufferUsage usage) {
        _setup(GL_ARRAY_BUFFER, data, size, usage);
    }



    
    void IndexBuffer::create(u64 size, BufferUsage usage) {
        _setup(GL_ELEMENT_ARRAY_BUFFER, size, usage);
    }
    void IndexBuffer::create(const void* data, u64 size, BufferUsage usage) {
        _setup(GL_ELEMENT_ARRAY_BUFFER, data, size, usage);
    }


    
    void StorageBuffer::create(u64 size, BufferUsage usage) {
        _setup(GL_SHADER_STORAGE_BUFFER, size, usage);
    }
    void StorageBuffer::create(const void* data, u64 size, BufferUsage usage) {
        _setup(GL_SHADER_STORAGE_BUFFER, data, size, usage);
    }
    
    void StorageBuffer::bindBase(u32 binding) {
        glBindBufferBase(GL_SHADER_STORAGE_BUFFER, binding, m_handle);
    }
    void StorageBuffer::bindRange(u32 binding, i32 offset, u64 size) {
        glBindBufferRange(GL_SHADER_STORAGE_BUFFER, binding, m_handle, offset, size);
    }

    void StorageBuffer::clear(u32 internalFormat, u32 format, u32 type, const void* data) {
        glClearNamedBufferData(m_handle, internalFormat, format, type, data);
    }
    void StorageBuffer::getData(void* data, u64 size, u64 offset) {
        glGetNamedBufferSubData(m_handle, offset, size, data);
    }

} // mk