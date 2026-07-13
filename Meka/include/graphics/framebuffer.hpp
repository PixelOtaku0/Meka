#pragma once

#include <core.hpp>
#include <texture.hpp>

namespace MK {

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