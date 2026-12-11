#include <span>
#include <utility>
#include <limits>

#include <utils.hpp>
#include <graphics/buffers.hpp>
#include <graphics/state.hpp>
#include <graphics/vertexArray.hpp>

#include <glad/glad.h>

namespace mk {

    namespace {

        // Number of components in a single attribute column. Matrix attributes
        // are expanded into multiple vec3/vec4 attributes below.
        u32 GetAttribComponentCount(AttributeType type) {
            switch (type) {
            case AttributeType::FLOAT:
            case AttributeType::INT:
            case AttributeType::UINT:
            case AttributeType::BOOL:
                return 1;
            case AttributeType::FLOAT2:
            case AttributeType::INT2:
            case AttributeType::UINT2:
                return 2;
            case AttributeType::FLOAT3:
            case AttributeType::INT3:
            case AttributeType::UINT3:
            case AttributeType::MAT3:
                return 3;
            case AttributeType::FLOAT4:
            case AttributeType::INT4:
            case AttributeType::UINT4:
            case AttributeType::MAT4:
                return 4;
            default:
                MK_ASSERT(0, "VertexArray", "Invalid vertex attribute type");
                return 0;
            }
        }

        u32 GetAttribSize(AttributeType type) {
            switch (type) {
            case AttributeType::FLOAT:  return sizeof(f32);
            case AttributeType::FLOAT2: return 2 * sizeof(f32);
            case AttributeType::FLOAT3: return 3 * sizeof(f32);
            case AttributeType::FLOAT4: return 4 * sizeof(f32);

            case AttributeType::INT:  return sizeof(i32);
            case AttributeType::INT2: return 2 * sizeof(i32);
            case AttributeType::INT3: return 3 * sizeof(i32);
            case AttributeType::INT4: return 4 * sizeof(i32);

            case AttributeType::UINT:  return sizeof(u32);
            case AttributeType::UINT2: return 2 * sizeof(u32);
            case AttributeType::UINT3: return 3 * sizeof(u32);
            case AttributeType::UINT4: return 4 * sizeof(u32);

            case AttributeType::MAT3: return 9 * sizeof(f32);
            case AttributeType::MAT4: return 16 * sizeof(f32);
            case AttributeType::BOOL: return sizeof(u8);
            default:
                MK_ASSERT(0, "VertexArray", "Invalid vertex attribute type");
                return 0;
            }
        }

        GLenum GetAttribGLType(AttributeType type) {
            switch (type) {
            case AttributeType::FLOAT:
            case AttributeType::FLOAT2:
            case AttributeType::FLOAT3:
            case AttributeType::FLOAT4:
            case AttributeType::MAT3:
            case AttributeType::MAT4:
                return GL_FLOAT;

            case AttributeType::INT:
            case AttributeType::INT2:
            case AttributeType::INT3:
            case AttributeType::INT4:
                return GL_INT;

            case AttributeType::UINT:
            case AttributeType::UINT2:
            case AttributeType::UINT3:
            case AttributeType::UINT4:
                return GL_UNSIGNED_INT;

            case AttributeType::BOOL:
                return GL_UNSIGNED_BYTE;

            default:
                MK_ASSERT(0, "VertexArray", "Invalid vertex attribute type");
                return GL_FLOAT;
            }
        }

        bool IsIntegerAttribute(AttributeType type) {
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
        }

        u32 GetMatrixColumnCount(AttributeType type) {
            if (type == AttributeType::MAT3) return 3;
            if (type == AttributeType::MAT4) return 4;
            return 1;
        }

        u32 GetLayoutStride(const VertexLayout& layout) {
            u64 end = 0;
            for (const VertexAttribute& attribute : layout.attributes) {
                const u64 attributeEnd = attribute.offset + GetAttribSize(attribute.type);
                if (attributeEnd < attribute.offset) {
                    MK_ASSERT(0, "VertexArray", "Vertex attribute offset overflow");
                    return 0;
                }
                if (attributeEnd > end)
                    end = attributeEnd;
            }

            if (end > std::numeric_limits<u32>::max()) {
                MK_ASSERT(0, "VertexArray", "Vertex layout stride exceeds u32 range");
                return 0;
            }
            return static_cast<u32>(end);
        }

        void ConfigureAttribute(const VertexAttribute& attribute, u32 binding) {
            const u32 columns = GetMatrixColumnCount(attribute.type);
            const u32 components = GetAttribComponentCount(attribute.type);
            const GLenum glType = GetAttribGLType(attribute.type);
            const bool integerInput = IsIntegerAttribute(attribute.type);
            const u64 columnByteSize = static_cast<u64>(components) * sizeof(f32);

            for (u32 column = 0; column < columns; ++column) {
                const u64 location64 = static_cast<u64>(attribute.location) + column;
                const u64 offset64 = attribute.offset + (static_cast<u64>(column) * columnByteSize);

                if (location64 > std::numeric_limits<GLuint>::max() ||
                    offset64 > std::numeric_limits<GLuint>::max()) {
                    MK_ASSERT(0, "VertexArray", "Vertex attribute location or relative offset exceeds OpenGL limits");
                    return;
                }

                const GLuint location = static_cast<GLuint>(location64);
                const GLuint relativeOffset = static_cast<GLuint>(offset64);

                glEnableVertexAttribArray(location);

                if (integerInput) {
                    glVertexAttribIFormat(location, static_cast<GLint>(components), glType, relativeOffset);
                }
                else {
                    // BOOL is represented in memory as u8 and converted to a
                    // floating-point attribute (0.0 or 1.0). Use a float shader
                    // input and compare against zero when a logical bool is needed.
                    glVertexAttribFormat(location,
                                         static_cast<GLint>(components),
                                         glType,
                                         attribute.normalized ? GL_TRUE : GL_FALSE,
                                         relativeOffset);
                }

                glVertexAttribBinding(location, binding);
            }
        }

    } // namespace

    VertexAttribute::VertexAttribute(u32 location, AttributeType type, bool normalized, u64 offset)
        : type(type), normalized(normalized), location(location), offset(offset) {}

    u32 VertexLayout::stride() {
        return GetLayoutStride(*this);
    }

    VertexArray::VertexArray() {
        // glCreateVertexArrays is core in 4.5. glGenVertexArrays is the 4.3 path.
        glGenVertexArrays(1, &m_handle);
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
        return *this;
    }

    Ref<VertexArray> VertexArray::create() {
        return std::shared_ptr<VertexArray>(new VertexArray);
    }

    void VertexArray::destroy() {
        if (m_handle == 0)
            return;

        // The weak reference may already be expired when this runs from the
        // destructor. Query the actual GL binding so the cached EBO reference
        // is also invalidated when this VAO is being deleted while active.
        GLint currentVAO = 0;
        glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &currentVAO);
        if (static_cast<GLuint>(currentVAO) == m_handle)
            unbindVertexArray();

        glDeleteVertexArrays(1, &m_handle);
        m_handle = 0;
    }

    void VertexArray::setVertexBuffer(u32 binding,
                                      const Ref<VertexBuffer>& buffer,
                                      const VertexLayout& layout) {
        if (m_handle == 0) {
            MK_ASSERT(0, "VertexArray", "Cannot configure an invalid VertexArray");
            return;
        }

        const u32 stride = GetLayoutStride(layout);
        if (stride > static_cast<u32>(std::numeric_limits<GLsizei>::max())) {
            MK_ASSERT(0, "VertexArray", "Vertex layout stride exceeds GLsizei range");
            return;
        }
        if (buffer && buffer->handle() == 0) {
            MK_ASSERT(0, "VertexArray", "Cannot attach an unallocated VertexBuffer");
            return;
        }

        // OpenGL 4.3 has the separate vertex-attrib binding model, but these
        // functions operate on the currently bound VAO (they are not DSA).
        GLint previousVAO = 0;
        glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &previousVAO);
        if (static_cast<GLuint>(previousVAO) != m_handle)
            glBindVertexArray(m_handle);

        glBindVertexBuffer(binding,
                           buffer ? buffer->handle() : 0,
                           0,
                           static_cast<GLsizei>(stride));

        for (const VertexAttribute& attribute : layout.attributes)
            ConfigureAttribute(attribute, binding);

        if (static_cast<GLuint>(previousVAO) != m_handle)
            glBindVertexArray(static_cast<GLuint>(previousVAO));
    }

    void VertexArray::setIndexBuffer(const Ref<IndexBuffer>& buffer) {
        if (m_handle == 0) {
            MK_ASSERT(0, "VertexArray", "Cannot configure an invalid VertexArray");
            return;
        }
        if (buffer && buffer->handle() == 0) {
            MK_ASSERT(0, "VertexArray", "Cannot attach an unallocated IndexBuffer");
            return;
        }

        GLint previousVAO = 0;
        glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &previousVAO);
        const bool wasThisVAOBound = (static_cast<GLuint>(previousVAO) == m_handle);

        if (!wasThisVAOBound)
            glBindVertexArray(m_handle);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffer ? buffer->handle() : 0);

        if (!wasThisVAOBound)
            glBindVertexArray(static_cast<GLuint>(previousVAO));

        // Keep the state manager's weak EBO reference coherent when this was
        // already the active, manager-tracked VAO.
        if (wasThisVAOBound) {
            const auto trackedVAO = getBoundVertexArray();
            if (trackedVAO && trackedVAO->handle() == m_handle) {
                if (buffer)
                    bindIndexBuffer(buffer);
                else
                    unbindIndexBuffer();
            }
        }
    }

} // namespace mk
