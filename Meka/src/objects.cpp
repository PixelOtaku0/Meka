#include <glad/glad.h>
#include <objects.hpp>
#include <window.hpp>
#include <texture.hpp>

namespace MK {

	//====> Helpers

	// Returns the number of components in the type, e.g. FLOAT2 (vec2) has 2 components.
	static u32 GetAttribCnt(AttribType type) {

		switch (type) {
		case AttribType::FLOAT1: return 1;
		case AttribType::FLOAT2: return 2;
		case AttribType::FLOAT3: return 3;
		case AttribType::FLOAT4: return 4;
		case AttribType::INT1: return 1;
		case AttribType::INT2: return 2;
		case AttribType::INT3: return 3;
		case AttribType::INT4: return 4;
		}

		// Assert when we get here, an invalid attribute was given.
		ASSERT(false, "Invalid Attibute !!!");
		return 0;
	};

	// Return the Attribute types size, e.g. FLOAT2 (vec2) has a size of 8-bytes
	static u32 GetAttribSize(AttribType type) {

		switch (type) {
		case AttribType::FLOAT1: return 1 * sizeof(f32);
		case AttribType::FLOAT2: return 2 * sizeof(f32);
		case AttribType::FLOAT3: return 3 * sizeof(f32);
		case AttribType::FLOAT4: return 4 * sizeof(f32);
		case AttribType::INT1: return 1 * sizeof(i32);
		case AttribType::INT2: return 2 * sizeof(i32);
		case AttribType::INT3: return 3 * sizeof(i32);
		case AttribType::INT4: return 4 * sizeof(i32);
		}

		// Assert when we get here, an invalid attribute was given.
		ASSERT(false, "Invalid Attibute !!!");
		return 0;
	};

	// Return the OpenGL Attribute type, e.g. FLOAT2 -> GL_FLOAT
	static GLenum GetAttribType(AttribType type) {

		switch (type) {
		case AttribType::FLOAT1: return GL_FLOAT;
		case AttribType::FLOAT2: return GL_FLOAT;
		case AttribType::FLOAT3: return GL_FLOAT;
		case AttribType::FLOAT4: return GL_FLOAT;
		case AttribType::INT1: return GL_INT;
		case AttribType::INT2: return GL_INT;
		case AttribType::INT3: return GL_INT;
		case AttribType::INT4: return GL_INT;
		}

		// Assert when we get here, an invalid attribute was given.
		ASSERT(false, "Invalid Attibute !!!");
		return 0;
	};

	// Check if the attribute is an integer or has Integer components.
	static bool IsInteger(AttribType type) {

		switch (type) {
		case AttribType::INT1:
		case AttribType::INT2:
		case AttribType::INT3:
		case AttribType::INT4:
			return true;
		default:
			return false;
		}
	};





	//====> Vertex Array
	VertexArray::VertexArray() {
		glGenVertexArrays(1, &m_id);
	}
	VertexArray::~VertexArray() {
		del();
	}
	VertexArray::VertexArray(VertexArray&& other) noexcept {
		m_id = std::exchange(other.m_id, 0);
	}
	VertexArray& VertexArray::operator=(VertexArray&& other) noexcept {
		if (this != &other) {
			del();
			m_id = std::exchange(other.m_id, 0);
		}
		return *this;
	}

	void VertexArray::bind() {
		glBindVertexArray(m_id);
	}
	void VertexArray::unbind() {
		glBindVertexArray(0);
	}
	void VertexArray::del() {
		if (m_id != 0) {
			glDeleteVertexArrays(1, &m_id);
			m_id = 0;
		}
	}





	//====> Vertex Buffer
	VertexBuffer::VertexBuffer() {
		glGenBuffers(1, &m_id);
	}
	VertexBuffer::~VertexBuffer() {
		del();
	}
	VertexBuffer::VertexBuffer(VertexBuffer&& other) noexcept {
		m_id = std::exchange(other.m_id, 0);
	}
	VertexBuffer& VertexBuffer::operator=(VertexBuffer&& other) noexcept {
		if (this != &other) {
			del();
			m_id = std::exchange(other.m_id, 0);
		}
		return *this;
	}

	void VertexBuffer::setData(const void* vertices, u64 size) {
		bind();
		glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW);
		m_size = size;
	}
	void VertexBuffer::setData(u64 size){
		bind();
		glBufferData(GL_ARRAY_BUFFER, size, nullptr, GL_DYNAMIC_DRAW);
		m_size = size;
	}
	void VertexBuffer::updData(u64 size, const void* data) {
		if (size == 0) return;

		bind();
		ASSERT((size <= m_size), "Failed to push vertex data to the GPU!");
		glBufferSubData(GL_ARRAY_BUFFER, 0, size, data);
	}
	void VertexBuffer::setLayout(std::initializer_list<AttribType> attributes) {

		u32 stride = 0;
		u32 offset = 0;
		u32 layout = 0;

		for (auto& attribute : attributes) {
			stride += GetAttribSize(attribute);
		}

		for (auto& attribute : attributes) {
			glEnableVertexAttribArray(layout);      // Enable the attribute layout.

			// Check if the attribute is an integer.
			if (IsInteger(attribute)) {

				glVertexAttribIPointer(
					layout,                                                             // The vertex attribute layout location.
					GetAttribCnt(attribute),                                            // The number of components in the given element, e.g. vec3 has 3 components.
					GetAttribType(attribute),                                           // The data type that is going to be stored in the vertex layout.
					stride,                                                             // The stride between vertex layouts, this is the number of bytes in the current layout.
					reinterpret_cast<const void*>(static_cast<uintptr_t>(offset))       // The offset from the start
				);

			} else {
				glVertexAttribPointer(
					layout,                                                             // The vertex attribute layout location.
					GetAttribCnt(attribute),                                            // The number of components in the given element, e.g. vec3 has 3 components.
					GetAttribType(attribute),                                           // The data type that is going to be stored in the vertex layout.
					GL_FALSE,                                                           // Is the stuff supposed to be normalized (In Sprocket this is a no by default).
					stride,                                                             // The stride between vertex layouts, this is the number of bytes in the current layout.
					reinterpret_cast<const void*>(static_cast<uintptr_t>(offset))       // The offset from the start
				);
			}

			layout += 1;
			offset += GetAttribSize(attribute);     // Add the size of the current layout
		}
	}
	void VertexBuffer::bind() {
		glBindBuffer(GL_ARRAY_BUFFER, m_id);
	}
	void VertexBuffer::del() {
		if (m_id != 0) {
			glDeleteBuffers(1, &m_id);
			m_id = 0;
		}
	}





	IndexBuffer::IndexBuffer() {
		glGenBuffers(1, &m_id);
	}
	IndexBuffer::~IndexBuffer() {
		del();
	}
	IndexBuffer::IndexBuffer(IndexBuffer&& other) noexcept {
		m_id = std::exchange(other.m_id, 0);
	}
	IndexBuffer& IndexBuffer::operator=(IndexBuffer&& other) noexcept {
		if (this != &other) {
			del();
			m_id = std::exchange(other.m_id, 0);
		}
		return *this;
	}

	void IndexBuffer::setData(const void* indices, u64 size) {
		bind();
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, indices, GL_STATIC_DRAW);
		m_size = size;
	}
	void IndexBuffer::setData(u64 size) {
		bind();
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, nullptr, GL_DYNAMIC_DRAW);
		m_size = size;
	}
	void IndexBuffer::updData(u64 size, const void* data) {
		if (size == 0) return;

		bind();
		ASSERT((size <= m_size), "Failed to push index data to the GPU!");
		glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, size, data);
	}
	void IndexBuffer::bind() const {
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_id);
	}
	void IndexBuffer::del() {
		if (m_id != 0) {
			glDeleteBuffers(1, &m_id);
			m_id = 0;
		}
	}


	StorageBuffer::StorageBuffer() {
		glGenBuffers(1, &m_id);
	}
	StorageBuffer::~StorageBuffer() {
		del();
	}
	StorageBuffer::StorageBuffer(StorageBuffer&& other) noexcept {
		m_id = std::exchange(other.m_id, 0);
	}
	StorageBuffer& StorageBuffer::operator=(StorageBuffer&& other) noexcept {
		if (this != &other) {
			del();
			m_id = std::exchange(other.m_id, 0);
		}
		return *this;
	}

	void StorageBuffer::setData(const void* indices, u64 size) {
		bind();
		glBufferData(GL_SHADER_STORAGE_BUFFER, size, indices, GL_STATIC_DRAW);
		m_size = size;
	}
	void StorageBuffer::setData(u64 size) {
		bind();
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, nullptr, GL_DYNAMIC_DRAW);
		m_size = size;
	}
	void StorageBuffer::updData(u64 size, const void* data) {
		if (size == 0) return;

		ASSERT((m_id != 0), "cannot write to invalid SSBO");
		bind();
		
		ASSERT((size <= m_size), "Failed to push index data to the GPU!");
		glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, size, data);
	}
	void StorageBuffer::bind() const {
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, m_id);
	}
	void StorageBuffer::del() {
		if (m_id != 0) {
			glDeleteBuffers(1, &m_id);
			m_id = 0;
		}
	}




	FrameBuffer::FrameBuffer() {
		glGenFramebuffers(1, &m_id);
	}

	void FrameBuffer::setData(const FrameBufferCreateConfig& createConfig) {
		m_createConfig = createConfig;
		resize(createConfig.width, createConfig.height);
	}
	
	void FrameBuffer::del() {
		if (m_id == 0) return;

		// Delete Attachments
		deleteAttachments();

		// Delete Frame Buffer
		glDeleteFramebuffers(1, &m_id);
		m_id = 0;
	}

	void FrameBuffer::deleteAttachments() {
		if (m_id == 0) return;

		// Delete Depth Attachment (could be a render buffer or a depth texture) if it exists
		if (m_depthAttachment != 0 && m_createConfig.depthAttachment != TextureFormat::NONE) {

			// delete based on the type.
			if (m_createConfig.depthAttachment == TextureFormat::D32 || m_createConfig.depthAttachment == TextureFormat::D24S8) {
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

	void FrameBuffer::bind() const {
		if (m_id == 0) return;
		glBindFramebuffer(GL_FRAMEBUFFER, m_id);
	}
	void FrameBuffer::unbind() const {
		if (m_id == 0) return;
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}

	void FrameBuffer::resize(u32 width, u32 height) {
		if (m_id == 0) return;

		// Delete the current attachments
		deleteAttachments();

		// Bind Frame Buffer
		bind();

		// Update create config
		m_createConfig.width = width;
		m_createConfig.height = height;

		std::vector<GLenum> drawBuffers;

		// Create color attachments
		for (u64 i = 0; i < m_createConfig.colorAttachments.size(); i++) {

			// Get the texture format
			TextureFormat& colorAttachment = m_createConfig.colorAttachments[i];
			TextureOpts info = MapInternal(colorAttachment);

			// Generate OpenGL Texture ID
			u32 texID = 0;
			glGenTextures(1, &texID);
			glBindTexture(GL_TEXTURE_2D, texID);
			glTexImage2D(GL_TEXTURE_2D, 0, info.internalFormat, m_createConfig.width, m_createConfig.height, 0, info.generalFormat, info.dataType, NULL);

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
		if (m_createConfig.depthAttachment != TextureFormat::NONE) {

			// Map to OpenGL format
			TextureOpts info = MapInternal(m_createConfig.depthAttachment);

			// figure out type, then create
			if (!m_createConfig.depthTexture) {

				// Generate OpenGL Render Buffer ID
				glGenRenderbuffers(1, &m_depthAttachment);
				glBindRenderbuffer(GL_RENDERBUFFER, m_depthAttachment);
				glRenderbufferStorage(GL_RENDERBUFFER, info.internalFormat, m_createConfig.width, m_createConfig.height);

				// Set up as a Frame Buffer Target
				glBindRenderbuffer(GL_RENDERBUFFER, 0);
				glFramebufferRenderbuffer(GL_FRAMEBUFFER, ((m_createConfig.depthAttachment == TextureFormat::D32) ? GL_DEPTH_ATTACHMENT : GL_DEPTH_STENCIL_ATTACHMENT), GL_RENDERBUFFER, m_depthAttachment);
			}
			else {

				// Generate OpenGL Texture ID
				glGenTextures(1, &m_depthAttachment);
				glBindTexture(GL_TEXTURE_2D, m_depthAttachment);
				glTexImage2D(GL_TEXTURE_2D, 0, info.internalFormat, m_createConfig.width, m_createConfig.height, 0, info.generalFormat, info.dataType, NULL);
				
				// Set texture configurations.
				glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
				glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
				glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
				glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

				// Set up as a Frame Buffer Target
				glFramebufferTexture2D(GL_FRAMEBUFFER, ((m_createConfig.depthAttachment == TextureFormat::D32) ? GL_DEPTH_ATTACHMENT : GL_DEPTH_STENCIL_ATTACHMENT), GL_TEXTURE_2D, m_depthAttachment, 0);
			}
		}

		// Tell GPU what buffer to draw to
		if (!drawBuffers.empty()) {
			glDrawBuffers(static_cast<GLsizei>(drawBuffers.size()), drawBuffers.data());
		}
		else if (m_createConfig.depthAttachment != TextureFormat::NONE) {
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
			ASSERT(0, errMsg);
		}

		// Unind Frame Buffer
		unbind();
	}

	u32 FrameBuffer::getColorAttachmentID(u32 index) const {
		if (m_id == 0) return 0;
		ASSERT((0 <= index && index <= m_createConfig.colorAttachments.size()), "'index' is out of bounds. the Frame Buffer has " + std::to_string(m_createConfig.colorAttachments.size()) + " color attachements");
		return m_colorAttachments[index];
	}
	u32 FrameBuffer::getDepthAttachemntID() const {
		if (m_id == 0) return 0;
		ASSERT((m_createConfig.depthAttachment != TextureFormat::NONE), "Frame Buffer has no depth attachment");
		return m_depthAttachment;
	}

	std::vector<u8> FrameBuffer::readPixels(u32 x, u32 y, u32 w, u32 h, u32 index) {
		if (m_id == 0) return {};
		ASSERT((0 <= index && index <= m_createConfig.colorAttachments.size()), "'index' is out of bounds. the Frame Buffer has " + std::to_string(m_createConfig.colorAttachments.size()) + " color attachements");

		// select read buffer.
		glReadBuffer(GL_COLOR_ATTACHMENT0 + index);

		TextureOpts opts = MapInternal(m_createConfig.colorAttachments[index]);
		std::vector<u8> data(opts.size * w * h, 0);

		glReadPixels(x, y, w, h, GL_FLOAT, GL_UNSIGNED_BYTE, data.data());

		// reset read buffer.
		glReadBuffer(GL_NONE);

		return data;
	}

	u32 FrameBuffer::getWidth() const {
		return m_createConfig.width;
	}
	u32 FrameBuffer::getHeight() const {
		return m_createConfig.height;
	}

} // MK