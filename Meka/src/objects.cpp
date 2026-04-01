#include <glad/glad.h>
#include <objects.hpp>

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
		m_assert(false, "Invalid Attibute !!!");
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
		m_assert(false, "Invalid Attibute !!!");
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
		m_assert(false, "Invalid Attibute !!!");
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
		// std::cout << "created vao: " << m_id << std::endl;
	}
	void VertexArray::del() {
		if (m_id != 0) {
			glDeleteVertexArrays(1, &m_id);
			// std::cout << "deleting vao: " << m_id << std::endl;
			m_id = 0;
		}
	}

	void VertexArray::bind() {
		glBindVertexArray(m_id);
	}
	void VertexArray::unbind() {
		glBindVertexArray(0);
	}





	//====> Vertex Buffer
	VertexBuffer::VertexBuffer() {
		glGenBuffers(1, &m_id);
		// std::cout << "created vbo: " << m_id << std::endl;
	}
	void VertexBuffer::del() {
		if (m_id != 0) {
			glDeleteBuffers(1, &m_id);
			// std::cout << "deleting vbo: " << m_id << std::endl;
			m_id = 0;
		}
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
		m_assert((size <= m_size), "Failed to push vertex data to the GPU!");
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





	IndexBuffer::IndexBuffer() {
		glGenBuffers(1, &m_id);
		// std::cout << "created ibo: " << m_id << std::endl;
	}
	void IndexBuffer::del() {
		if (m_id != 0) {
			glDeleteBuffers(1, &m_id);
			// std::cout << "deleting ibo: " << m_id << std::endl;
			m_id = 0;
		}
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

	// update the buffer data
	void IndexBuffer::updData(u64 size, const void* data) {
		if (size == 0) return;

		bind();
		m_assert((size <= m_size), "Failed to push index data to the GPU!");
		glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, size, data);
	}

	void IndexBuffer::bind() const {
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_id);
	}

} // MK