#pragma once

#include "config.hpp"
#include "texture.hpp"

namespace MK {

	// Attribute types
	enum class AttribType : u8 {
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
		VertexArray(const VertexArray&) = delete;
		VertexArray& operator=(const VertexArray&) = delete;
		VertexArray(VertexArray&& other) noexcept;
		VertexArray& operator=(VertexArray&& other) noexcept;

		void bind();
		void unbind();

	private:
		void del();

	private:
		u32 m_id = 0;
	};


	// Vertex Buffer
	class VertexBuffer {
	public:
		VertexBuffer();
		~VertexBuffer();
		VertexBuffer(const VertexBuffer&) = delete;
		VertexBuffer& operator=(const VertexBuffer&) = delete;
		VertexBuffer(VertexBuffer&& other) noexcept;
		VertexBuffer& operator=(VertexBuffer&& other) noexcept;

		void setData(const void* vertices, u64 size);
		void setData(u64 size);
		void updData(u64 size, const void* data);
		void setLayout(std::initializer_list<AttribType> attributes);
		void bind();

	private:
		void del();

	private:
		u32 m_id = 0;
		u32 m_size = 0;
	};


	// Index Buffer
	class IndexBuffer {
	public:
		IndexBuffer();
		~IndexBuffer();
		IndexBuffer(const IndexBuffer&) = delete;
		IndexBuffer& operator=(const IndexBuffer&) = delete;
		IndexBuffer(IndexBuffer&& other) noexcept;
		IndexBuffer& operator=(IndexBuffer&& other) noexcept;

		void setData(const void* indices, u64 size);
		void setData(u64 size);
		void updData(u64 size, const void* data);
		void bind() const;

	private:
		void del();

	private:
		u32 m_id = 0;
		u32 m_size = 0;
	};


	// Frame Buffer

	// Create information for a Frame Buffer.
	struct FrameBufferCreateConfig {
		u32 width = 0;												// FrameBuffer Width
		u32 height = 0;												// FrameBuffer Height
		bool depthTexture = false;									// Depth Buffer type. if 'true' Depth will render to a readable texture, else Depth will render to a non-readable render buffer
		TextureFormat depthAttachment = TextureFormat::NONE;		// Depth Attachment Format
		std::vector<TextureFormat> colorAttachments;				// Color Attachment Formats
	};

	// Frame Buffer
	class FrameBuffer {
	public:
		FrameBuffer();

		void setData(const FrameBufferCreateConfig& createConfig);
		void resize(u32 width, u32 height);

		void bind() const;
		void unbind() const;
		void del();

		u32 getColorAttachmentID(u32 index = 0) const;
		u32 getDepthAttachemntID() const;

		std::vector<u8> readPixels(u32 x, u32 y, u32 w, u32 h, u32 index = 0);

		u32 getWidth() const { return m_width; }
		u32 getHeight() const { return m_height; }

	private:
		void deleteAttachments();

	private:

		// FBO specific info
		u32 m_id = 0;
		u32 m_width = 0;
		u32 m_height = 0;

		// Config
		FrameBufferCreateConfig m_createConfig = {};

		// Render targets
		u32 m_depthAttachment = 0;
		std::vector<u32> m_colorAttachments;

	};

} // MK