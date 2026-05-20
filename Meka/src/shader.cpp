#include <shader.hpp>
#include <glad/glad.h>

namespace MK {

	enum class ShaderCompType: u8 {
		VERT,
		FRAG,
		PROG
	};

    static bool checkStatus(GLuint object, ShaderCompType type) {
        i32 success = 0;
        char infoLog[512] = {};

        switch (type) {

        // Check vertex shader compilation status
        case ShaderCompType::VERT:
            glGetShaderiv(object, GL_COMPILE_STATUS, &success);

            if (!success) {
                glGetShaderInfoLog(object, 512, NULL, infoLog);
                std::cout << "\033[1;31mShader failed to compile VERT SHADER: " << infoLog << "\033[0m\n";
                return false;
            }
            break;
        
        // Check fragment shader compilation status
        case ShaderCompType::FRAG:
            glGetShaderiv(object, GL_COMPILE_STATUS, &success);

            if (!success) {
                glGetShaderInfoLog(object, 512, NULL, infoLog);
                std::cout << "\033[1;31mShader failed to compile FRAG SHADER: " << infoLog << "\033[0m\n";
                return false;
            }
            break;

        // Check shader program link status
        case ShaderCompType::PROG:
            glGetProgramiv(object, GL_LINK_STATUS, &success);

            if (!success) {
                glGetShaderInfoLog(object, 512, NULL, infoLog);
                std::cout << "\033[1;31mShader failed to link SHADER PROGRAM: " << infoLog << "\033[0m\n";
                return false;
            }
            break;
        }

        return true;
    }


    Shader::~Shader() {
        reset();
    }

    Ref<Shader> Shader::Create(const ShaderCreateConfig& createConfig) {

        // TODO: when necessary, re-implement this entire part when I finally add the geometry and compute shaders.

        // Create shader.
        Ref<Shader> shader = MakeRef<Shader>();

        const char* vs = createConfig.vertSrc.c_str();
        const char* fs = createConfig.fragSrc.c_str();

        // Compile vert shader
        GLuint vert_shader = 0;
        vert_shader = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vert_shader, 1, &vs, NULL);
        glCompileShader(vert_shader);

        if (!checkStatus(vert_shader, ShaderCompType::VERT)) {
            glDeleteShader(vert_shader);
            return nullptr;
        }

        // Compile frag shader
        GLuint frag_shader = 0;
        frag_shader = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(frag_shader, 1, &fs, NULL);
        glCompileShader(frag_shader);

        if (!checkStatus(frag_shader, ShaderCompType::FRAG)) {
            glDeleteShader(vert_shader);
            glDeleteShader(frag_shader);
            return nullptr;
        }

        // Link shader program
        shader->id = glCreateProgram();
        glAttachShader(shader->id, vert_shader);
        glAttachShader(shader->id, frag_shader);
        glLinkProgram(shader->id);

        if (!checkStatus(shader->id, ShaderCompType::PROG)) {
            glDeleteShader(vert_shader);
            glDeleteShader(frag_shader);
            return nullptr;
        }

        // Cleanup.
        glDeleteShader(vert_shader);
        glDeleteShader(frag_shader);

        // return the shader
        return shader;

    }
    Ref<Shader> Shader::Load(const ShaderLoadConfig& loadConfig) {

        // Get shader source code from disk.
        ShaderCreateConfig createConfig = {};
        createConfig.vertSrc = readF(loadConfig.vertPath);
        createConfig.fragSrc = readF(loadConfig.vertPath);

        // Create the shader
        return Create(createConfig);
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

} // MK