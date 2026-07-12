#pragma once

#include <core.hpp>

namespace MK {

    // The shader data types which a vertex attribute will represent
    enum class AttributeType : u8 {

        FLOAT,
        FLOAT2,
        FLOAT3,
        FLOAT4,

        INT,
        INT2,
        INT3,
        INT4,

        UINT,
        UINT2,
        UINT3,
        UINT4,

        MAT3,
        MAT4,

        BOOL
    };


    // The vertex attribute wrapper
    struct VertexAttribute {
        AttributeType   type;
        bool            normalized;
        u32             location;
        u64             offset;

        VertexAttribute(u32 location, AttributeType type, bool normalized = false, u64 offset = 0);
    };


    // Describes how the bytes in the buffers pointed to by the vertex array object are to be used.
    struct VertexLayout {
        std::vector<VertexAttribute> attributes;

        u32 stride();
    };


    // The OpenGL Vertex Array Object Wrapper
    class _VertexArray {
    public:
        _VertexArray();
        virtual ~_VertexArray();
        
        _VertexArray(const _VertexArray&) = delete;
        _VertexArray& operator=(const _VertexArray&) = delete;

        _VertexArray(const _VertexArray&& other) noexcept;
        _VertexArray& operator=(const _VertexArray&& other) noexcept;

        void destroy();

        void bind();
        void unbind();

        void setVertexBuffer(u32 binding, const class _VertexBuffer& buffer, const VertexLayout& layout);
        void setIndexBuffer(const class _IndexBuffer& buffer);

        [[nodiscard]] u32 handle() const { return m_handle; }

    private:
        u32 m_handle = 0;
    };

} // MK