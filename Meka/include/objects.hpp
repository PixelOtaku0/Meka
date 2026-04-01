#pragma once

#include "config.hpp"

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

		void bind();
		void unbind();
        void del();

	private:
		u32 m_id;
	};


    // Vertex Buffer
    class VertexBuffer {
    public:
        VertexBuffer();

        void setData(const void* vertices, u64 size);
        void setData(u64 size);

        // update the buffer data
        void updData(u64 size, const void* data);

        // set the attribute layout, this will determine which layout location will be used within the shader.
        void setLayout(std::initializer_list<AttribType> attributes);

        void bind();
        void del();

    private:
        u32 m_id;
        u32 m_size = 0;
    };


    // Index Buffer
    class IndexBuffer {
    public:
        IndexBuffer();

        void setData(const void* indices, u64 size);
        void setData(u64 size);

        // update the buffer data
        void updData(u64 size, const void* data);

        void bind() const;
        void del();

    private:
        u32 m_id;
        u32 m_size = 0;
    };


    // Frame Buffer

    // Stores create information for a Frame Buffer Texture.
    struct FrameBufferTextureCreateConfig {

    };

    // Create information for a Frame Buffer.
    struct FrameBufferCreateConfig {

    };

    // Frame Buffer
    class FrameBuffer {
    public:
        FrameBuffer();

        void bind() const;
        void resize(u32 width, u32 height);
        void del();

    private:

        u32 m_id = 0;
        i32 m_width = 1;
        i32 m_height = 1;




    };

} // MK