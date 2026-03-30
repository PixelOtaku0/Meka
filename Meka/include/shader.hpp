#pragma once

#include "config.hpp"
#include "asset_base.hpp"

namespace MK {

	// Shader program type
	enum class ShaderType {
		VERT_FRAG,					// describes a shader program that has a custom vertex shader and fragment shader.
	};

	// Configurations for when loading a shader from disk.
	struct ShaderLoadConfig {
		str vertPath = "";			// path to the vertex shader.
		str fragPath = "";			// path to the fragment shader.

		// TODP: add support for geometry shaders and compute shaders.

		ShaderType type = ShaderType::VERT_FRAG;
	};


	// Configurations for when loading a shader from disk.
	struct ShaderCreateConfig {
		str vertSrc = "";			// vertex shader source code as a string.
		str fragSrc = "";			// fragment shader source code as a string.

		// TODP: add support for geometry shaders and compute shaders.

		ShaderType type = ShaderType::VERT_FRAG;
	};

	class Shader : public Asset {
	public:
		Shader() = default;
		~Shader();

		// create a shader using shader source code on disk.
		static Ref<Shader> Load(const ShaderLoadConfig& loadConfig);

		// create a shader using shader source code within the code.
		static Ref<Shader> Create(const ShaderCreateConfig& createConfig);

		void bind() const;		// bind shader.
		void reset();			// delete shader.

		// Get the uniform location with the given ID
		i32 GetUniformLocation(const str& name) const;

		// Set a uniform.
		void SetTexture(const str& name, u32 texture_ID, u8 texture_unit) const;
		void SetCubeMap(const str& name, u32 texture_ID) const;
		void SetBool(const str& name, bool value) const;
		void SetInt(const str& name, u32 value) const;
		void SetInt(const str& name, i32 value) const;
		void SetFloat(const str& name, f32 value) const;
		void SetVec2(const str& name, f32 x, f32 y) const;
		void SetVec2(const str& name, vec2 vector) const;
		void SetVec3(const str& name, f32 x, f32 y, f32 z) const;
		void SetVec3(const str& name, vec3 vector) const;
		void SetVec4(const str& name, f32 x, f32 y, f32 z, f32 w) const;
		void SetVec4(const str& name, vec4 vector) const;
		void SetMat4(const str& name, mat4 value) const;

	private:
		u32 id = 0;				// the OpenGL shader ID.
	};

} // MK