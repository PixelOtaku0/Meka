#include <glad/glad.h>
#include <graphics/state.hpp>
#include <graphics/framebuffer.hpp>
#include <systems/renderer.hpp>
#include <systems/window.hpp>
#include <graphics/texture.hpp>

namespace mk {

    FrameBuffer::FrameBuffer() {
		glGenFramebuffers(1, &m_handle);
	}

	void FrameBuffer::setData(const FrameBufferCreateConfig& createConfig) {

		m_width						= createConfig.width;
		m_height					= createConfig.height;
		m_hasDepthTexture			= createConfig.depthTexture;
		m_depthAttachmentFormat		= createConfig.depthAttachment;
		m_colorAttachmentFormats	= createConfig.colorAttachments;

		resize(createConfig.width, createConfig.height);
	}
	
	void FrameBuffer::del() {
		if (m_handle == 0) return;

		// Delete Attachments
		deleteAttachments();

		// Delete Frame Buffer
		glDeleteFramebuffers(1, &m_handle);
		m_handle = 0;
	}

	void FrameBuffer::deleteAttachments() {
		if (m_handle == 0) return;

		// Delete Depth Attachment (could be a render buffer or a depth texture) if it exists
		if (m_depthAttachment != 0 && m_depthAttachmentFormat != TextureFormat::NONE) {

			// delete based on the type.
			if (m_depthAttachmentFormat == TextureFormat::D32 || m_depthAttachmentFormat == TextureFormat::D24S8) {
				glDeleteRenderbuffers(1, &m_depthAttachment);
			}
			else {
				glDeleteTextures(1, &m_depthAttachment);
			}

			// reset attachment
			m_depthAttachment = 0;
		}

		// Delete Color Attachments
		glDeleteTextures(static_cast<GLsizei>(m_colorAttachments.size()), m_colorAttachments.data());
		m_colorAttachments.clear();
	}

	void FrameBuffer::resize(u32 width, u32 height) {
		if (m_handle == 0) return;

		// Delete the current attachments
		deleteAttachments();

		// Bind Frame Buffer
		bindFrameBuffer( (*this) );

		// Update create config
		m_width = width;
		m_height = height;

		std::vector<GLenum> drawBuffers;

		// Create color attachments
		for (u64 i = 0; i < m_colorAttachmentFormats.size(); i++) {

			// Get the texture format
			TextureFormat& colorAttachment = m_colorAttachmentFormats[i];
			TextureOpts info = MapInternal(colorAttachment);

			// Generate OpenGL Texture ID
			u32 texID = 0;
			glGenTextures(1, &texID);
			glBindTexture(GL_TEXTURE_2D, texID);
			glTexImage2D(GL_TEXTURE_2D, 0, info.internalFormat, m_width, m_height, 0, info.generalFormat, info.dataType, NULL);

			// Set texture configurations.
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

			// Set texture swizzle (for single-channel textures)
			if (colorAttachment == TextureFormat::R) {
				GLint swizzle[4] = { GL_RED, GL_RED, GL_RED, GL_ONE };		// map r, g, and b to RED then a to 1.0
				glTextureParameteriv(texID, GL_TEXTURE_SWIZZLE_RGBA, swizzle);
			}

			// Store texture ID
			m_colorAttachments.push_back(texID);

			// Set up as a Frame Buffer Target
			glBindTexture(GL_TEXTURE_2D, 0);
			glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0 + i, GL_TEXTURE_2D, texID, 0);
			drawBuffers.push_back(GL_COLOR_ATTACHMENT0 + i);

		}

		// Create depth buffer
		if (m_depthAttachmentFormat != TextureFormat::NONE) {

			// Map to OpenGL format
			TextureOpts info = MapInternal(m_depthAttachmentFormat);

			// figure out type, then create
			if (!m_hasDepthTexture) {

				// Generate OpenGL Render Buffer ID
				glGenRenderbuffers(1, &m_depthAttachment);
				glBindRenderbuffer(GL_RENDERBUFFER, m_depthAttachment);
				glRenderbufferStorage(GL_RENDERBUFFER, info.internalFormat, m_width, m_height);

				// Set up as a Frame Buffer Target
				glBindRenderbuffer(GL_RENDERBUFFER, 0);
				glFramebufferRenderbuffer(GL_FRAMEBUFFER, ((m_depthAttachmentFormat == TextureFormat::D32) ? GL_DEPTH_ATTACHMENT : GL_DEPTH_STENCIL_ATTACHMENT), GL_RENDERBUFFER, m_depthAttachment);
			}
			else {

				// Generate OpenGL Texture ID
				glGenTextures(1, &m_depthAttachment);
				glBindTexture(GL_TEXTURE_2D, m_depthAttachment);
				glTexImage2D(GL_TEXTURE_2D, 0, info.internalFormat, m_width, m_height, 0, info.generalFormat, info.dataType, NULL);
				
				// Set texture configurations.
				glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
				glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
				glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
				glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

				// Set up as a Frame Buffer Target
				glFramebufferTexture2D(GL_FRAMEBUFFER, ((m_depthAttachmentFormat == TextureFormat::D32) ? GL_DEPTH_ATTACHMENT : GL_DEPTH_STENCIL_ATTACHMENT), GL_TEXTURE_2D, m_depthAttachment, 0);
			}
		}

		// Tell GPU what buffer to draw to
		if (!drawBuffers.empty()) {
			glDrawBuffers(static_cast<GLsizei>(drawBuffers.size()), drawBuffers.data());
		}
		else if (m_depthAttachmentFormat != TextureFormat::NONE) {
			glDrawBuffer(GL_NONE);
			glReadBuffer(GL_NONE);
		}

		// Check completeness
		GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
		if (status != GL_FRAMEBUFFER_COMPLETE) {
			str errMsg = "FrameBuffer incomplete: ";

			switch (status) {
			case GL_FRAMEBUFFER_INCOMPLETE_ATTACHMENT:
				errMsg += "FrameBuffer Incomplete Attachment!";
				break;

			case GL_FRAMEBUFFER_INCOMPLETE_MISSING_ATTACHMENT:
				errMsg += "FrameBuffer Missing Attachment!";
				break;

			case GL_FRAMEBUFFER_UNSUPPORTED:
				errMsg += "FrameBuffer Unsupported Attachment!";
				break;

			default:
				errMsg += "Could not decern error type!";
				break;
			}
			MK_ASSERT(0, "FrameBuffer", "{}", errMsg);
		}

		// Unbind Frame Buffer
		unbindFrameBuffer();
	}
	void FrameBuffer::tryResize(u32 width, u32 height) {

		// Avoid unnecessary resizing. TODO: revise this early return check, I might need to have an assert somewhere here
		if ((m_width == width && m_height == height) || (width == 0.0f && height == 0.0f)) return;

		// Call the forced resize
		resize(width, height);
	}

	u32 FrameBuffer::getColorAttachmentID(u32 index) const {
		if (m_handle == 0) return 0;
		MK_ASSERT((0 <= index && index <= m_colorAttachments.size()), "FrameBuffer", "'index' is out of bounds. the Frame Buffer has {} color attachements", std::to_string(m_colorAttachments.size()));
		return m_colorAttachments[index];
	}
	u32 FrameBuffer::getDepthAttachemntID() const {
		if (m_handle == 0) return 0;
		MK_ASSERT((m_depthAttachmentFormat != TextureFormat::NONE), "FrameBuffer", "Frame Buffer has no depth attachment");
		return m_depthAttachment;
	}

	std::vector<u8> FrameBuffer::readPixels(u32 x, u32 y, u32 w, u32 h, u32 index) {
		if (m_handle == 0) return {};
		MK_ASSERT((0 <= index && index <= m_colorAttachments.size()), "FrameBuffer", "'index' is out of bounds. the Frame Buffer has {} color attachements", std::to_string(m_colorAttachments.size()));

		// select read buffer.
		glReadBuffer(GL_COLOR_ATTACHMENT0 + index);

		TextureOpts opts = MapInternal(m_colorAttachmentFormats[index]);
		std::vector<u8> data(opts.size * w * h, 0);

		glReadPixels(x, y, w, h, GL_FLOAT, GL_UNSIGNED_BYTE, data.data());

		// reset read buffer.
		glReadBuffer(GL_NONE);

		return data;
	}

	u32 FrameBuffer::getWidth() const {
		return m_width;
	}
	u32 FrameBuffer::getHeight() const {
		return m_height;
	}
	u32 FrameBuffer::getHandle() const {
		return m_handle;
	}

} // mk