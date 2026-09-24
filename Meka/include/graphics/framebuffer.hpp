#pragma once

#include <core.hpp>
#include <graphics/texture.hpp>

namespace mk {

	// Create information for a Frame Buffer.
	struct FrameBufferCreateConfig {
		bool depthTexture = false;									// If 'true' Depth will render to a readable texture, else Depth will render to a non-readable render buffer (assuming depthAttachment isn't NONE)
		u32 width = 1;												// FrameBuffer Width
		u32 height = 1;												// FrameBuffer Height
		TextureFormat depthAttachment = TextureFormat::NONE;		// Depth Attachment Format. If 'NONE' the frameBuffer will have no depth attachment
		std::vector<TextureFormat> colorAttachments;				// Color Attachment Formats
	};

	// Frame Buffer
	class FrameBuffer {
		friend class Renderer;
	public:

		FrameBuffer();

		void setData(const FrameBufferCreateConfig& createConfig);		// Set the Buffer data (i.e. attachment formats, depth format, etc.)
		void resize(u32 width, u32 height);								// Resize the Buffer (no checks, it just happens)
		void tryResize(u32 width, u32 height);							// Resize the Buffer if there is a mismatch in the given and current dimensions
		void del();														// Delete the Buffer from GPU memory

		u32 getColorAttachmentID(u32 index = 0) const;
		u32 getDepthAttachemntID() const;

		std::vector<u8> readPixels(u32 x, u32 y, u32 w, u32 h, u32 index = 0);

		u32 getWidth() const;
		u32 getHeight() const;
		u32 getHandle() const;

	private:
		void deleteAttachments();

	private:

		// FBO specific info
		bool m_hasDepthTexture = false;									// If true, depth will be rendered onto a normal texture, otherwise, depth will be rendered to a render buffer.
		u32 m_handle = 0;												// The OpenGL ID/Handle given to this specific framebuffer
		
		u32 m_width = 0;												// The width of all the attachments
		u32 m_height = 0;												// The height of all the attachments
		
		TextureFormat m_depthAttachmentFormat = TextureFormat::NONE;	// The format of the depth attachement
		std::vector<TextureFormat> m_colorAttachmentFormats;			// The formats of all the color attachments

		u32 m_depthAttachment = 0;										// The OpenGL ID/Handle given to the depth attachment
		std::vector<u32> m_colorAttachments;							// The OpenGL ID's/Handle's given to each of the color attachements

	};

} // mk