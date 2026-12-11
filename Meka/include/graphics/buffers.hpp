#pragma once

#include <span>
#include <core.hpp>

namespace mk {

    class Buffer;
    class VertexBuffer;
    class IndexBuffer;
    class StorageBuffer;

    // Usage hint supplied to the driver when the buffer's data store is allocated.
    enum class BufferUsage : u8 {
        STATIC,
        DYNAMIC,
        STREAM
    };

    // Access mode used when mapping a buffer.
    enum class BufferAccess : u8 {
        READ,
        WRITE
    };

    // Base class for Meka's common OpenGL buffer wrappers.
    class Buffer {
        friend class VertexBuffer;
        friend class IndexBuffer;
        friend class StorageBuffer;

        Buffer() = default;

    public:
        virtual ~Buffer();

        Buffer(const Buffer&) = delete;
        Buffer& operator=(const Buffer&) = delete;

        Buffer(Buffer&& other) noexcept;
        Buffer& operator=(Buffer&& other) noexcept;

        void free();
        void destroy();

        template<typename T>
        void setData(std::span<const T> data, u64 offset = 0) {
            setData(data.data(), data.size_bytes(), offset);
        }
        void setData(const void* data, u64 size, u64 offset = 0);

        void* map(BufferAccess access);
        void unmap();

        [[nodiscard]] u32 handle() const { return m_handle; }
        [[nodiscard]] u32 target() const { return m_target; }
        [[nodiscard]] u64 size() const { return m_size; }

    protected:
        void _setup(u32 target, u64 size, BufferUsage usage);
        void _setup(u32 target, const void* data, u64 size, BufferUsage usage);

    protected:
        u32 m_handle = 0;
        u32 m_target = 0;
        u64 m_size = 0;
        BufferUsage m_usage = BufferUsage::STATIC;
    };

    class VertexBuffer : public Buffer {
        VertexBuffer() = default;

    public:
        static Ref<VertexBuffer> create();
        ~VertexBuffer() = default;

        VertexBuffer(const VertexBuffer&) = delete;
        VertexBuffer& operator=(const VertexBuffer&) = delete;

        VertexBuffer(VertexBuffer&& other) noexcept = default;
        VertexBuffer& operator=(VertexBuffer&& other) noexcept = default;

        template<typename T>
        void alloc(std::span<const T> data, BufferUsage usage = BufferUsage::STATIC) {
            alloc(data.data(), data.size_bytes(), usage);
        }
        void alloc(u64 size, BufferUsage usage = BufferUsage::STATIC);
        void alloc(const void* data, u64 size, BufferUsage usage = BufferUsage::STATIC);
    };

    class IndexBuffer : public Buffer {
        IndexBuffer() = default;

    public:
        static Ref<IndexBuffer> create();
        ~IndexBuffer() = default;

        IndexBuffer(const IndexBuffer&) = delete;
        IndexBuffer& operator=(const IndexBuffer&) = delete;

        IndexBuffer(IndexBuffer&& other) noexcept = default;
        IndexBuffer& operator=(IndexBuffer&& other) noexcept = default;

        template<typename T>
        void alloc(std::span<const T> data, BufferUsage usage = BufferUsage::STATIC) {
            alloc(data.data(), data.size_bytes(), usage);
        }
        void alloc(u64 size, BufferUsage usage = BufferUsage::STATIC);
        void alloc(const void* data, u64 size, BufferUsage usage = BufferUsage::STATIC);

        [[nodiscard]] u32 count() const { return static_cast<u32>(m_size / sizeof(u32)); }
    };

    class StorageBuffer : public Buffer {
        StorageBuffer() = default;

    public:
        static Ref<StorageBuffer> create();
        ~StorageBuffer() = default;

        StorageBuffer(const StorageBuffer&) = delete;
        StorageBuffer& operator=(const StorageBuffer&) = delete;

        StorageBuffer(StorageBuffer&& other) noexcept = default;
        StorageBuffer& operator=(StorageBuffer&& other) noexcept = default;

        template<typename T>
        void alloc(std::span<const T> data, BufferUsage usage = BufferUsage::STATIC) {
            alloc(data.data(), data.size_bytes(), usage);
        }
        void alloc(u64 size, BufferUsage usage = BufferUsage::STATIC);
        void alloc(const void* data, u64 size, BufferUsage usage = BufferUsage::STATIC);

        void bindBase(u32 binding);
        void bindRange(u32 binding, i32 offset, u64 size);

        void clear(u32 internalFormat, u32 format, u32 type, const void* data);
        void getData(void* data, u64 size, u64 offset = 0);
    };

} // namespace mk
