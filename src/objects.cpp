#include <glad/glad.h>
#include <objects.hpp>

namespace MK {

	//====> Helpers

	static u32 GetAttribCnt(AttribType type) {

		// Return the number of components in the type, e.g. FLOAT2 (vec2/ivec2) has 2 components.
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

	static u32 GetAttribSize(AttribType type) {

		// Return the Attribute types size.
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

	static GLenum GetAttribType(AttribType type) {

		// Return the Attribute types size.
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

	static bool IsInteger(AttribType type) {

		// Check if the attribute is an integer.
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
		std::cout << "Creating Vertex Array! ";
		glGenVertexArrays(1, &m_id);
		std::cout << "ID = " << m_id << std::endl;
		bind();
	}
	VertexArray::~VertexArray() {
		if (m_id != 0) {
			std::cout << "Deleting Vertex Array!\n";
			glDeleteVertexArrays(1, &m_id);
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
		std::cout << "Creating Vertex Buffer! ";
		glGenBuffers(1, &m_id);
		std::cout << "ID = " << m_id << std::endl;
	}
	VertexBuffer::~VertexBuffer() {
		if (m_id != 0) {
			std::cout << "Deleting Vertex Buffer!\n";
			glDeleteBuffers(1, &m_id);
			m_id = 0;
		}
	}

	void VertexBuffer::setData(f32* vertices, u64 size) {
		bind();
		glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW);
	}
	void VertexBuffer::setData(u64 size) {
		bind();
		glBufferData(GL_ARRAY_BUFFER, size, nullptr, GL_DYNAMIC_DRAW);
	}

	void VertexBuffer::updData(u64 size, const void* data) {
		bind();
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
		std::cout << "Creating Index Buffer! ";
		glGenBuffers(1, &m_id);
		std::cout << "ID = " << m_id << std::endl;
		bind();
	}
	IndexBuffer::~IndexBuffer() {
		if (m_id != 0) {
			std::cout << "Deleting Index Buffer!\n";
			glDeleteBuffers(1, &m_id);
			m_id = 0;
		}
	}

	void IndexBuffer::setData(u32* indices, u64 size) {
		bind();
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, indices, GL_STATIC_DRAW);
	}
	void IndexBuffer::bind() {
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_id);
	}

} // MK