
#include <span>
#include <utility>

#include <utils.hpp>
#include <graphics/buffers.hpp>
#include <graphics/vertexArray.hpp>

#include <glad/glad.h>

namespace mk {

    // Returns the number of components in the type, e.g. FLOAT2 (vec2) has 2 components.
	static u32 getAttribCnt(AttributeType type) {
		switch (type) {

            case AttributeType::FLOAT   : return 1;
            case AttributeType::FLOAT2  : return 2;
            case AttributeType::FLOAT3  : return 3;
            case AttributeType::FLOAT4  : return 4;

            case AttributeType::INT     : return 1;
            case AttributeType::INT2    : return 2;
            case AttributeType::INT3    : return 3;
            case AttributeType::INT4    : return 4;

            case AttributeType::UINT    : return 1;
            case AttributeType::UINT2   : return 2;
            case AttributeType::UINT3   : return 3;
            case AttributeType::UINT4   : return 4;

            case AttributeType::MAT3    : return 9;
            case AttributeType::MAT4    : return 16;
            
            case AttributeType::BOOL    : return 1;
		}

		MK_ASSERT(0, "VertexArray", "Invalid Attibute !!!");
		return 0;
	};

	// Return the Attribute types size, e.g. FLOAT2 (vec2) has a size of 8-bytes
	static u32 getAttribSize(AttributeType type) {
		switch (type) {

            case AttributeType::FLOAT   : return 1 * sizeof(f32);
            case AttributeType::FLOAT2  : return 2 * sizeof(f32);
            case AttributeType::FLOAT3  : return 3 * sizeof(f32);
            case AttributeType::FLOAT4  : return 4 * sizeof(f32);

            case AttributeType::INT     : return 1 * sizeof(i32);
            case AttributeType::INT2    : return 2 * sizeof(i32);
            case AttributeType::INT3    : return 3 * sizeof(i32);
            case AttributeType::INT4    : return 4 * sizeof(i32);

            case AttributeType::UINT    : return 1 * sizeof(u32);
            case AttributeType::UINT2   : return 2 * sizeof(u32);
            case AttributeType::UINT3   : return 3 * sizeof(u32);
            case AttributeType::UINT4   : return 4 * sizeof(u32);

            case AttributeType::MAT3    : return 9 * sizeof(f32);
            case AttributeType::MAT4    : return 16* sizeof(f32);
            
            case AttributeType::BOOL    : return 1 * sizeof(u8);
		}

		// Assert when we get here, an invalid attribute was given.
		MK_ASSERT(0, "VertexArray", "Invalid Attibute !!!");
		return 0;
	};

	// Return the OpenGL Attribute type, e.g. FLOAT2 -> GL_FLOAT
	static GLenum getAttribType(AttributeType type) {
		switch (type) {

            case AttributeType::FLOAT   : return GL_FLOAT;
            case AttributeType::FLOAT2  : return GL_FLOAT;
            case AttributeType::FLOAT3  : return GL_FLOAT;
            case AttributeType::FLOAT4  : return GL_FLOAT;

            case AttributeType::INT     : return GL_INT;
            case AttributeType::INT2    : return GL_INT;
            case AttributeType::INT3    : return GL_INT;
            case AttributeType::INT4    : return GL_INT;

            case AttributeType::UINT    : return GL_UNSIGNED_INT;
            case AttributeType::UINT2   : return GL_UNSIGNED_INT;
            case AttributeType::UINT3   : return GL_UNSIGNED_INT;
            case AttributeType::UINT4   : return GL_UNSIGNED_INT;

            case AttributeType::MAT3    : return GL_FLOAT;
            case AttributeType::MAT4    : return GL_FLOAT;
            
            case AttributeType::BOOL    : return GL_UNSIGNED_BYTE;
		}

		// Assert when we get here, an invalid attribute was given.
		MK_ASSERT(0, "VertexArray", "Invalid Attibute !!!");
		return 0;
	};

	// Check if the attribute is an integer or has Integer components.
	static bool isIntegerAttrib(AttributeType type) {
		switch (type) {
            case AttributeType::INT:
            case AttributeType::INT2:
            case AttributeType::INT3:
            case AttributeType::INT4:
            case AttributeType::UINT:
            case AttributeType::UINT2:
            case AttributeType::UINT3:
            case AttributeType::UINT4:
                return true;

            default:
                return false;
		}
	};

    
    VertexAttribute::VertexAttribute(u32 location, AttributeType type, bool normalized, u64 offset)
        : location(location), type(type), normalized(normalized), offset(offset) {}

    
    u32 VertexLayout::stride() {
        u32 result = 0;
        for (auto& attribute : attributes) result += getAttribSize(attribute.type);
        return result;
    }

    
    VertexArray::VertexArray() {
        destroy();
        glCreateVertexArrays(1, &m_handle);
    }
    VertexArray::~VertexArray() {
        destroy();
    }
    VertexArray::VertexArray(VertexArray&& other) noexcept {
        m_handle = std::exchange(other.m_handle, 0);
    }
    VertexArray& VertexArray::operator=(VertexArray&& other) noexcept {
        if (this != &other) {
            destroy();

            m_handle = std::exchange(other.m_handle, 0);
        }
        return (*this);
    }

    void VertexArray::destroy() {
        if (m_handle) {
            glDeleteVertexArrays(1, &m_handle);
            m_handle = 0;
        }
    }

    void VertexArray::bind() {
        glBindVertexArray(m_handle);
    }
    void VertexArray::unbind() {
        glBindVertexArray(0);
    }
    
    void VertexArray::setVertexBuffer(u32 binding, const VertexBuffer& buffer, const VertexLayout& layout) {

        // Calculate the stride
		u32 stride = 0;
        for (auto& attribute : layout.attributes) stride += getAttribSize(attribute.type);
        
        // ...
        glVertexArrayVertexBuffer(
            m_handle,
            binding,
            buffer.handle(),
            0,
            stride
        );

        // do the rest of the stuff
        for (auto& attribute : layout.attributes) {

            glEnableVertexArrayAttrib(
                m_handle,
                attribute.location
            );

            if (isIntegerAttrib(attribute.type)) {
                glVertexArrayAttribIFormat(
                    m_handle,
                    attribute.location,
                    getAttribCnt(attribute.type),
                    getAttribType(attribute.type),
                    attribute.offset
                );

            } else {
                glVertexArrayAttribFormat(
                    m_handle,
                    attribute.location,
                    getAttribCnt(attribute.type),
                    getAttribType(attribute.type),
                    attribute.normalized,
                    attribute.offset
                );
                
            }

            glVertexArrayAttribBinding(
                m_handle,
                attribute.location,
                binding
            );
        }
    }
    void VertexArray::setIndexBuffer(const IndexBuffer& buffer) {
        glVertexArrayElementBuffer(
            m_handle,
            buffer.handle()
        );
    }

} // mk