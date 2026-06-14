#include <shader.hpp>
#include <glad/glad.h>

namespace MK {

    static std::unordered_map<str, ShaderStage> stringToStage = {
    
        {"vertex", ShaderStage::VERTEX},
        {"fragment", ShaderStage::FRAGMENT},
        {"geometry", ShaderStage::GEOMETRY},
        {"compute", ShaderStage::COMPUTE},

    };

    Shader::~Shader() {
        reset();
    }

    Ref<Shader> Shader::Create(path p, const ShaderCreateConfig& createConfig) {
        Ref<Shader> shader = MakeRef<Shader>();

        std::cout << "Creating shader: '" << p << "'\n";

        std::vector<ShaderSource> sources;
        i32 current = -1;

        // generate shader sources from the contents of the shader asset file.
        for (auto& ln : split(createConfig.source, { '\n' })) {
            std::vector<str> tokens = split(ln);                // NB: This guarantees that the vector has at least one element, even if it's an empty string.
            
            if (tokens[0] == "#type") {
                m_assert((tokens.size() == 2), "The type declaration should strictly be '#type <shader stage>'");   // TODO: make proper warnings and stuff later

                ShaderSource newShaderSource = {};
                auto it = stringToStage.find(tokens[1]);
                m_assert((it != stringToStage.end()), "Invalid keyword after type, expected 'vertex', 'geometry', 'fragment', or 'compute'");
                newShaderSource.stage = it->second;
                newShaderSource.source = "#version 430 core";

                sources.push_back(newShaderSource);
                current = sources.size() - 1;
                
            } else if (current >= 0) {
                sources[current].source += "\n" + ln;
            }
        }

        
        // the shader asset files should NOT be empty.
        m_assert((!sources.empty()), "The shader asset file '" + p.string() + "' is incomplete. Could not compile");


        Shader::Type type = Shader::Type::STANDARD;

        u32 progID;

        if (sources.size() == 1 && sources[0].stage == ShaderStage::COMPUTE) {
            m_assert(0, "Compute shaders not supported yet");
            // TODO: create a compute shader API
            
            u32 compShader = SHADER_ID_NILL;

        } else {

            u32 vertShader = SHADER_ID_NILL;
            u32 geomShader = SHADER_ID_NILL;
            u32 fragShader = SHADER_ID_NILL;

            // compile the shaders
            for (auto& source : sources) {

                // the raw source code for the shader
                const char* raw = source.source.c_str();

                switch (source.stage) {
                case ShaderStage::VERTEX:
                    m_assert((vertShader == SHADER_ID_NILL), "Cannot have multiple identical types in the same shader asset!");

                    std::cout << "VERTEX SHADER:\n" << raw << std::endl;

                    vertShader = glCreateShader(GL_VERTEX_SHADER);
                    glShaderSource(vertShader, 1, &raw, NULL);
                    glCompileShader(vertShader);

                    if (!checkCompileStatus(vertShader, source.stage)) return nullptr;
                    break;

                case ShaderStage::GEOMETRY:
                    m_assert((geomShader == SHADER_ID_NILL), "Cannot have multiple identical types in the same shader asset!");

                    std::cout << "GEOMETRY SHADER:\n" << raw << std::endl;

                    geomShader = glCreateShader(GL_VERTEX_SHADER);
                    glShaderSource(geomShader, 1, &raw, NULL);
                    glCompileShader(geomShader);

                    if (!checkCompileStatus(geomShader, source.stage)) return nullptr;
                    break;

                case ShaderStage::FRAGMENT:
                    m_assert((fragShader == SHADER_ID_NILL), "Cannot have multiple identical types in the same shader asset!");

                    std::cout << "FRAGMENT SHADER:\n" << raw << std::endl;

                    fragShader = glCreateShader(GL_VERTEX_SHADER);
                    glShaderSource(fragShader, 1, &raw, NULL);
                    glCompileShader(fragShader);
                    
                    if (!checkCompileStatus(fragShader, source.stage)) return nullptr;
                    break;

                default:
                    break;
                }
            }

            // make sure that the STANDARD shader program has a vertex shader and fragment shader.
            m_assert((vertShader != SHADER_ID_NILL), "Expected a vertex shader");
            m_assert((fragShader != SHADER_ID_NILL), "Expected a fragment shader");

            // Link shader program
            progID = glCreateProgram();
            glAttachShader(progID, vertShader);
            glAttachShader(progID, fragShader);
            if (geomShader != SHADER_ID_NILL)
                glAttachShader(progID, geomShader);
            glLinkProgram(progID);

            if (!checkLinkStatus(progID)) {
                glDeleteShader(vertShader);
                glDeleteShader(fragShader);
                if (geomShader != SHADER_ID_NILL)
                    glDeleteShader(geomShader);
                return nullptr;
            }

            printf("vert: %s\ngeom: %s\nfrag: %s\nprog: %s\n", progID, vertShader, geomShader, fragShader);
    
            // Cleanup.
            glDeleteShader(vertShader);
            glDeleteShader(fragShader);
            if (geomShader != SHADER_ID_NILL) glDeleteShader(vertShader);
        }

        return nullptr;
    }

    Ref<Shader> Shader::Load(path p) {
        str f = readF(p.lexically_normal().string());
        ShaderCreateConfig cfg = { f };
        return Shader::Create(p, cfg);
    }

	void Shader::bind() const {
        m_assert((id != 0), "Attempting to bind to an invalid shader ID");
		glUseProgram(id);
	}
	void Shader::reset() {
		if (id != 0) {
			glDeleteProgram(id);
			id = 0;
		}
	}


    i32 Shader::GetUniformLocation(str name) {
        auto it = m_uniformLocationCache.find(name);

        // if the uniform location is in the cache, return the cached location.
        if (it != m_uniformLocationCache.end()) return it->second;

        // if the uniform location isn't in the cache, get it from the shader.
        i32 uniformLocation = glGetUniformLocation(id, name.c_str());
        m_uniformLocationCache[name] = uniformLocation;
        return uniformLocation;
    }


    void Shader::SetTexture(const str& name, u32 texture_ID, u8 texture_unit) {
        SetInt(name, texture_unit);
        glActiveTexture(GL_TEXTURE0 + texture_unit);
        glBindTexture(GL_TEXTURE_2D, texture_ID);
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
    void Shader::SetInt(const str& name, u32 value) {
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

    
	bool Shader::checkCompileStatus(u32 object, ShaderStage stage) {
        i32 success = 0;
        char infoLog[512] = {};

        // If the shader compiled successfully, return true
        glGetShaderiv(object, GL_COMPILE_STATUS, &success);
        if (success) return true;
        glGetShaderInfoLog(object, 512, NULL, infoLog);
        
        // Generate error message
        std::stringstream ss;
        ss << "Failed to COMPILE ";

        switch (stage) {
            case ShaderStage::VERTEX:   ss << "VERTEX"; break;
            case ShaderStage::GEOMETRY: ss << "GEOMETRY"; break;
            case ShaderStage::FRAGMENT: ss << "VERTEX"; break;
            case ShaderStage::COMPUTE:  ss << "FRAGMENT"; break;
            default: break;
        }

        ss << " shader:\n" << infoLog << std::endl;

        // Display error message
        std::cout << ss.str() << std::endl;

        // return result;
        return false;
    }
    bool Shader::checkLinkStatus(u32 object) {
        i32 success = 0;
        char infoLog[512] = {};

        // If the program linked successfully, return true
        glGetProgramiv(object, GL_LINK_STATUS, &success);
        if (success) return true;
        glGetShaderInfoLog(object, 512, NULL, infoLog);

        // Display error message
        std::cout << "Failed to LINK program:\n " << infoLog << std::endl;

        // return result
        return false;

    }

} // MK