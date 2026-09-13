#pragma once

#include <core.hpp>
#include <span>

namespace mk {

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
    class VertexArray {
    public:
        VertexArray();
        virtual ~VertexArray();
        
        VertexArray(const VertexArray&) = delete;
        VertexArray& operator=(const VertexArray&) = delete;

        VertexArray(VertexArray&& other) noexcept;
        VertexArray& operator=(VertexArray&& other) noexcept;

        void destroy();

        void bind();
        void unbind();

        void setVertexBuffer(u32 binding, const class VertexBuffer& buffer, const VertexLayout& layout);
        void setIndexBuffer(const class IndexBuffer& buffer);

        [[nodiscard]] u32 handle() const { return m_handle; }

    private:
        u32 m_handle = 0;
    };

} // mk