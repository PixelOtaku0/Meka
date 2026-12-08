#include <graphics/shader.hpp>
#include <utils.hpp>

#include <glad/glad.h>

namespace mk {

    constexpr u32 SHADER_ID_NILL = UINT32_MAX;

    enum class ShaderStage : u8 {
        VERTEX,
        GEOMETRY,
        FRAGMENT,
        COMPUTE,
    };

    struct ShaderSource {
        ShaderStage stage;
        str source;
    };

    static std::unordered_map<str, ShaderStage> stringToStage = {
    
        {"vertex", ShaderStage::VERTEX},
        {"geometry", ShaderStage::GEOMETRY},
        {"fragment", ShaderStage::FRAGMENT},
        {"compute", ShaderStage::COMPUTE},

    };

    static bool checkCompileStatus(u32 object, ShaderStage stage) {
        i32 success = 0;
        char infoLog[512] = {};

        // If the shader compiled successfully, return true
        glGetShaderiv(object, GL_COMPILE_STATUS, &success);
        if (success) return true;
        glGetShaderInfoLog(object, 512, NULL, infoLog);

        // Generate error message
        str s;

        switch (stage) {
        case ShaderStage::VERTEX:   s = "VERTEX"; break;
        case ShaderStage::GEOMETRY: s = "GEOMETRY"; break;
        case ShaderStage::FRAGMENT: s = "FRAGMENT"; break;
        case ShaderStage::COMPUTE:  s = "COMPUTE"; break;
        default: break;
        }

        // Display error message
        MK_ERROR("Shader", "Failed to compile {} shader:\n{}", s, infoLog);

        // return result;
        return false;
    }
    static bool checkLinkStatus(u32 object) {
        i32 success = 0;
        char infoLog[512] = {};

        // If the program linked successfully, return true
        glGetProgramiv(object, GL_LINK_STATUS, &success);
        if (success) return true;
        glGetProgramInfoLog(object, 512, NULL, infoLog);

        // Display error message
        MK_ERROR("Shader", "Failed to link PROGRAM:\n{}", infoLog);

        // return result
        return false;

    }

    Shader::~Shader() {
        reset();
    }

    Ref<Shader> Shader::Create(path p, const ShaderCreateConfig& createConfig) {

        Ref<Shader> shader = MakeRef<Shader>();
        bool done = false;

        std::vector<ShaderSource> sources;
        i32 current = -1;

        // get every individual line in the source code.
        for (auto& ln : split(createConfig.source, { '\n' })) {

            // split the line into meaningful tokens while stripping out whitespace.
            std::vector<str> tokens = split(ln);
            if (tokens.empty()) continue;
            
            // create a new shader if we encounter the '#type' directive
            if (tokens[0] == "#type") {
                MK_ASSERT((tokens.size() == 2), "Shader", "The type declaration should strictly be '#type <shader stage>'");

                ShaderSource newShaderSource = {};
                auto it = stringToStage.find(tokens[1]);
                MK_ASSERT((it != stringToStage.end()), "Shader", "Invalid keyword after type, expected 'vertex', 'geometry', 'fragment', or 'compute'");
                newShaderSource.stage = it->second;
                newShaderSource.source = "#version 430 core\n";

                sources.push_back(newShaderSource);
                current = sources.size() - 1;
                
            // push every other other line into the current shader's source code.
            } else if (current >= 0) {
                for (u64 i = 0; i < tokens.size(); i++) {
                    sources[current].source += tokens[i] + ((i == tokens.size() - 1) ? '\n' : ' ');
                }
            }
        }
        
        // the shader asset files should NOT be empty.
        MK_ASSERT((!sources.empty()), "Shader", "The shader asset file '{}' is incomplete. Could not compile", p.string());
        
        // Variables to store the shader ids
        u32 vertShader = SHADER_ID_NILL;
        u32 geomShader = SHADER_ID_NILL;
        u32 fragShader = SHADER_ID_NILL;
        u32 compShader = SHADER_ID_NILL;

        // compile the appropriate type of shader
        if (sources.size() == 1 && sources[0].stage == ShaderStage::COMPUTE) {
            
            // Set the shader type
            shader->m_type = Shader::Type::COMPUTE;
            
            // get the raw source code for the shader
            const char* raw = sources[0].source.c_str();

            // Check for COMPILE errors. TODO: probably assert or generate an error.
            compShader = glCreateShader(GL_COMPUTE_SHADER);
            glShaderSource(compShader, 1, &raw, NULL);
            glCompileShader(compShader);

            if (!checkCompileStatus(compShader, sources[0].stage)) goto CLEANUP;
            
            // Link shader program
            shader->m_id = glCreateProgram();
            glAttachShader(shader->m_id, compShader);
            glLinkProgram(shader->m_id);

            // Cache work group size
            glGetProgramiv(shader->m_id, GL_COMPUTE_WORK_GROUP_SIZE, glm::value_ptr(shader->m_workGroupSize));

            // Check for LINKER errors
            if (!checkLinkStatus(shader->m_id)) goto CLEANUP;

            done = true;

        } else {

            // Set the shader type
            shader->m_type = Shader::Type::STANDARD;

            // compile the shaders
            for (auto& source : sources) {

                // get the raw source code for the shader
                const char* raw = source.source.c_str();

                switch (source.stage) {
                case ShaderStage::VERTEX:
                    MK_ASSERT((vertShader == SHADER_ID_NILL), "Shader", "Cannot have multiple identical types in the same shader asset!");
                    
                    // Check for COMPILE errors. TODO: probably assert or generate an error.
                    vertShader = glCreateShader(GL_VERTEX_SHADER);
                    glShaderSource(vertShader, 1, &raw, NULL);
                    glCompileShader(vertShader);

                    if (!checkCompileStatus(vertShader, source.stage)) goto CLEANUP;
                    break;

                case ShaderStage::GEOMETRY:
                    MK_ASSERT((geomShader == SHADER_ID_NILL), "Shader", "Cannot have multiple identical types in the same shader asset!");

                    geomShader = glCreateShader(GL_GEOMETRY_SHADER);
                    glShaderSource(geomShader, 1, &raw, NULL);
                    glCompileShader(geomShader);

                    // Check for COMPILE errors. TODO: probably assert or generate an error.
                    if (!checkCompileStatus(geomShader, source.stage)) goto CLEANUP;
                    break;

                case ShaderStage::FRAGMENT:
                    MK_ASSERT((fragShader == SHADER_ID_NILL), "Shader", "Cannot have multiple identical types in the same shader asset!");

                    fragShader = glCreateShader(GL_FRAGMENT_SHADER);
                    glShaderSource(fragShader, 1, &raw, NULL);
                    glCompileShader(fragShader);
                    
                    // Check for COMPILE errors. TODO: probably assert or generate an error.
                    if (!checkCompileStatus(fragShader, source.stage)) goto CLEANUP;
                    break;

                default:
                    // I believe the code should never reach here, the previous bits already handle this.
                    break;
                }
            }

            // STANDARD shaders MUST at least have a vertex and fragment shader.
            MK_ASSERT((vertShader != SHADER_ID_NILL), "Shader", "Expected a vertex shader");
            MK_ASSERT((fragShader != SHADER_ID_NILL), "Shader", "Expected a fragment shader");

            // Link shader program
            shader->m_id = glCreateProgram();
            glAttachShader(shader->m_id, vertShader);
            glAttachShader(shader->m_id, fragShader);
            if (geomShader != SHADER_ID_NILL) glAttachShader(shader->m_id, geomShader);
            glLinkProgram(shader->m_id);

            // Check for LINKER errors
            if (!checkLinkStatus(shader->m_id)) goto CLEANUP;

            done = true;
    
        }
        
        // Cleanup.
        CLEANUP:

        if (vertShader != SHADER_ID_NILL) glDeleteShader(vertShader);
        if (fragShader != SHADER_ID_NILL) glDeleteShader(fragShader);
        if (geomShader != SHADER_ID_NILL) glDeleteShader(geomShader);
        if (compShader != SHADER_ID_NILL) glDeleteShader(compShader);
        
        if (!done) {
            for (auto& source : sources) {
                std::stringstream ss;
    
                // Output the shader type
                switch (source.stage) {
                case ShaderStage::VERTEX:   ss << "Shader VERTEX:\n"; break;
                case ShaderStage::GEOMETRY: ss << "Shader GEOMETRY:\n"; break;
                case ShaderStage::FRAGMENT: ss << "Shader FRAGMENT:\n"; break;
                case ShaderStage::COMPUTE:  ss << "Shader COMPUTE:\n"; break;
                }
    
                // Output the lines of the shader
                std::vector<str> lines = split(source.source, { '\n' });
                for (u64 i = 0; i < lines.size(); i++) ss << std::format("{:<5}| {} ", i, lines[i]);

                // Log the error
                str errMsg = ss.str();
                MK_ERROR("Shader", "{}", errMsg);
            }
        }

        // finally, return the new shader
        return done ? shader : nullptr;
    }

    Ref<Shader> Shader::Load(path p) {
        str f = readF(p.lexically_normal().string());
        ShaderCreateConfig cfg = { f };
        return Shader::Create(p, cfg);
    }

	void Shader::bind() const {
        MK_ASSERT((m_id != 0), "Shader", "Attempting to bind to an invalid shader ID");
		glUseProgram(m_id);
	}
	void Shader::reset() {
		if (m_id != 0) {
			glDeleteProgram(m_id);
			m_id = 0;
		}
	}


    i32 Shader::GetUniformLocation(str name) {
        auto it = m_uniformLocationCache.find(name);

        // if the uniform location is in the cache, return the cached location.
        if (it != m_uniformLocationCache.end()) return it->second;

        // if the uniform location isn't in the cache, get it from the shader.
        i32 uniformLocation = glGetUniformLocation(m_id, name.c_str());
        m_uniformLocationCache[name] = uniformLocation;
        return uniformLocation;
    }


    void Shader::SetTexture(const str& name, u32 texture_ID, u8 texture_unit) {
        glActiveTexture(GL_TEXTURE0 + texture_unit);
        glBindTexture(GL_TEXTURE_2D, texture_ID);
        SetInt(name, texture_unit);
    };
    void Shader::SetCubeMap(const str& name, u32 texture_ID) {
        glBindTexture(GL_TEXTURE_CUBE_MAP, texture_ID);
    }
    void Shader::SetBool(const str& name, bool value) {
        glUniform1i(GetUniformLocation(name), (i32)value);
    };
    void Shader::SetInt(const str& name, i32 value) {
        glUniform1i(GetUniformLocation(name), value);
    };
    void Shader::SetUInt(const str& name, u32 value) {
        glUniform1ui(GetUniformLocation(name), value);
    };
    void Shader::SetFloat(const str& name, f32 value) {
        glUniform1f(GetUniformLocation(name), value);
    };
    void Shader::SetVec2(const str& name, f32 x, f32 y) {
        glUniform2f(GetUniformLocation(name), x, y);
    };
    void Shader::SetVec2(const str& name, vec2 vector) {
        glUniform2f(GetUniformLocation(name), vector.x, vector.y);
    };
    void Shader::SetVec3(const str& name, f32 x, f32 y, f32 z) {
        glUniform3f(GetUniformLocation(name), x, y, z);
    };
    void Shader::SetVec3(const str& name, vec3 vector) {
        glUniform3f(GetUniformLocation(name), vector.x, vector.y, vector.z);
    };
    void Shader::SetVec4(const str& name, f32 x, f32 y, f32 z, f32 w) {
        glUniform4f(GetUniformLocation(name), x, y, z, w);
    }
    void Shader::SetVec4(const str& name, vec4 vector) {
        glUniform4f(GetUniformLocation(name), vector.x, vector.y, vector.z, vector.w);
    }
    void Shader::SetMat4(const str& name, mat4 value) {
        glUniformMatrix4fv(GetUniformLocation(name), 1, GL_FALSE, glm::value_ptr(value));
    }



    void Shader::dispatch(u32 x, u32 y, u32 z) {
        MK_ASSERT((m_type == Shader::Type::COMPUTE), "Shader", "'dispatch()' is only valid for COMPUTE shaders");
        MK_ASSERT((m_id != 0), "Shader", "Attempting to dispatch invalid shader");
        glDispatchCompute(x, y, z);
    }
	void Shader::barrier() {
        glMemoryBarrier(GL_ALL_BARRIER_BITS);
    }
	void Shader::setImage(const str& name, u32 textureID, i32 textureUnit, u32 access, u32 format) {
        MK_ASSERT((m_type == Shader::Type::COMPUTE), "Shader", "'setImage(...)' is only valid for COMPUTE shaders, try 'SetTexture(...)'");
        glBindImageTexture(textureUnit, textureID, 0, GL_FALSE, 0, access, format);
    }
	ivec3 Shader::getWorkGroupSize() {
        return m_workGroupSize;
    }

} // mk