#pragma once

#include <config.hpp>

namespace MK {

    // Attribute types
    enum class AttribType: u8 {
        FLOAT1,
        FLOAT2,
        FLOAT3,
        FLOAT4,
        INT1,
        INT2,
        INT3,
        INT4,
    };

	// Vertex Array
    class VertexArray {
	public:
		VertexArray();
		~VertexArray();

		void bind();
		void unbind();

	private:
		u32 m_id = 0;
	};


    // Vertex Buffer
    class VertexBuffer {
    public:
        VertexBuffer();
        ~VertexBuffer();

        void setData(f32* vertices, u64 size);
        void setData(u64 size);

        // update the buffer data
        void updData(u64 size, const void* data);

        // set the attribute layout, this will determine which layout location will be used within the shader.
        void setLayout(std::initializer_list<AttribType> attributes);

        void bind();
        void unbind();

    private:
        u32 m_id;
    };


    // Index Buffer
    class IndexBuffer {
    public:
        IndexBuffer();
        ~IndexBuffer();

        void setData(u32* indices, u64 size);

        void bind();
        void unbind();

    private:
        u32 m_id;
    };

} // MK