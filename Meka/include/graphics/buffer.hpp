#pragma once

#include <core.hpp>

namespace MK {

    /*
    Gives a hint to the GPU on what to optimize a buffer for:
        - `STATIC` for buffers that aren't expected to be updated.
        - `DYNAMIC` for buffer that are expected to be updated often.
        - `STREAM` for buffers that are expected to be updated very frequently.

    Using the appropriate one may improve performance.
    */
    enum class BufferUsage : u8 {
        STATIC,
        DYNAMIC,
        STREAM
    };

    /*
    Tells the GPU how a buffer will be used:
        - `READ` for when one wants to read from a buffer.
        - `WRITE` for when one wants to write to a buffer.
    */
    enum class BufferAccess : u8 {
        READ,
        WRITE
    };


    class Buffer;
    class _VertexBuffer;
    class _IndexBuffer;
    class _StorageBuffer;


    // The base class for `Meka`'s abstractions of common OpenGL buffer objects.
    class Buffer {
        friend class _VertexBuffer;
        friend class _IndexBuffer;
        friend class _StorageBuffer;
    public:

        Buffer() = default;
        virtual ~Buffer();
        
        Buffer(const Buffer&) = delete;
        Buffer& operator=(const Buffer&) = delete;

        Buffer(const Buffer&& other) noexcept;
        Buffer& operator=(const Buffer&& other) noexcept;

        void destroy();

        void bind();
        void unbind();

        void setData(const void* data, u64 size, u64 offset = 0);
        
        template<typename T>
        void setData(std::span<const T> data, u64 offset = 0) {
            setData(
                data.data(),
                data.size_bytes(),
                offset
            );
        }

        void* map(BufferAccess access);
        void unmap();

        [[nodiscard]] u32 handle() const { return m_handle; }
        [[nodiscard]] u32 target() const { return m_target; }
        [[nodiscard]] u64 size() const { return m_size; }

    protected:

        void _setup(u32 target, u64 size, BufferUsage usage);
        void _setup(u32 target, const void* data, u64 size, BufferUsage usage);

    protected:

        u32 m_handle = 0;                               // The OpenGL ID if the buffer.
        u32 m_target = 0;                               // The Type of OpenGL buffer, e.g. GL_ELEMENT_BUFFER
        u64 m_size = 0;                                 // The Amount of Storage/Memory/RAM/VRAM allocated for this buffer.
        BufferUsage m_usage = BufferUsage::STATIC;      // This determines how the buffer will be used or how often it'll be updated.

    };



    // An abstraction/wrapper of an OpenGL vertex buffer object
    class _VertexBuffer : public Buffer {
    public:
        _VertexBuffer() = default;
        ~_VertexBuffer() = default;
        
        void create(u64 size, BufferUsage usage = BufferUsage::STATIC);
        void create(const void* data, u64 size, BufferUsage usage = BufferUsage::STATIC);

        template<typename T>
        void create(std::span<const T> data, BufferUsage usage = BufferUsage::STATIC) {
            create(
                data.data(),
                data.size_bytes(),
                usage
            );
        }
    };


    
    // An abstraction/wrapper of an OpenGL element array buffer object
    class _IndexBuffer : public Buffer {
    public:
        _IndexBuffer() = default;
        ~_IndexBuffer() = default;
        
        void create(u64 size, BufferUsage usage = BufferUsage::STATIC);
        void create(const void* data, u64 size, BufferUsage usage = BufferUsage::STATIC);

        template<typename T>
        void create(std::span<const T> data, BufferUsage usage = BufferUsage::STATIC) {
            create(
                data.data(),
                data.size_bytes(),
                usage
            );
        }

        [[nodiscard]] u32 count() const { return static_cast<u32>(m_size / sizeof(u32)); }
    };

    
    
    // An abstraction/wrapper of an OpenGL shader storage buffer object
    class _StorageBuffer : public Buffer {
    public:
        _StorageBuffer() = default;
        ~_StorageBuffer() = default;
        
        void create(u64 size, BufferUsage usage = BufferUsage::STATIC);
        void create(const void* data, u64 size, BufferUsage usage = BufferUsage::STATIC);

        template<typename T>
        void create(std::span<const T> data, BufferUsage usage = BufferUsage::STATIC) {
            create(
                data.data(),
                data.size_bytes(),
                usage
            );
        }

        void bindBase(u32 binding);
        void bindRange(u32 binding, i32 offset, u64 size);

        void clear(u32 internalFormat, u32 format, u32 type, const void* data);
        void getData(void* data, u64 size, u64 offset = 0);
    };

} // MK