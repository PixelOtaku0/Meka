#pragma once

#include "core.hpp"
#include "texture.hpp"

// TODO: restructure a lot of this to make it easier to use while exposing more low-level stuff.

namespace MK {

	// Attribute types. TODO: rename this, I don't like having to retype 'AttribType::...' all the time.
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
		void setLayout(std::initializer_list<AttribType> attributes);		// TODO: Move this out of here so that I can use em for SSBOs.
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


	// Storage Buffer
	class StorageBuffer {
	public:
		StorageBuffer();
		~StorageBuffer();
		StorageBuffer(const StorageBuffer&) = delete;
		StorageBuffer& operator=(const StorageBuffer&) = delete;
		StorageBuffer(StorageBuffer&& other) noexcept;
		StorageBuffer& operator=(StorageBuffer&& other) noexcept;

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

		u32 getWidth() const;
		u32 getHeight() const;

	private:
		void deleteAttachments();

	private:

		// FBO specific info
		u32 m_id = 0;

		// Config
		FrameBufferCreateConfig m_createConfig = {};

		// Render targets
		u32 m_depthAttachment = 0;
		std::vector<u32> m_colorAttachments;

	};

} // MK