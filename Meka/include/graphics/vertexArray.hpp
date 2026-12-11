#pragma once

#include <core.hpp>
#include <span>

namespace mk {

    // The shader data types which a vertex attribute will represent.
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

    struct VertexAttribute {
        AttributeType type;
        bool normalized;
        u32 location;
        u64 offset;

        VertexAttribute(u32 location, AttributeType type, bool normalized = false, u64 offset = 0);
    };

    // Describes how the bytes in the vertex buffer are laid out.
    struct VertexLayout {
        std::vector<VertexAttribute> attributes;

        u32 stride();
    };

    // OpenGL Vertex Array Object wrapper.
    class VertexArray {
        // Construct through create().
        VertexArray();

    public:
        static Ref<VertexArray> create();
        ~VertexArray();

        VertexArray(const VertexArray&) = delete;
        VertexArray& operator=(const VertexArray&) = delete;

        VertexArray(VertexArray&& other) noexcept;
        VertexArray& operator=(VertexArray&& other) noexcept;

        void destroy();

        void setVertexBuffer(u32 binding, const Ref<class VertexBuffer>& buffer, const VertexLayout& layout);
        void setIndexBuffer(const Ref<class IndexBuffer>& buffer);

        [[nodiscard]] u32 handle() const { return m_handle; }

    private:
        u32 m_handle = 0;
    };

} // namespace mk
