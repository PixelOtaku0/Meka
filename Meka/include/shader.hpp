#pragma once

#include "config.hpp"
#include "asset_base.hpp"

namespace MK {

	constexpr u32 SHADER_ID_NILL = UINT32_MAX;

	// Configurations for when creating a shader.
	struct ShaderCreateConfig {
		str source = "";
	};
	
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
	
	class Shader : public Asset {
	public:

		enum class Type {
			STANDARD,
			COMPUTE,
		};

		Shader() = default;
		~Shader();

		// create a shader using shader source code on disk.
		static Ref<Shader> Load(path p);

		// create a shader using shader source code within the code.
		static Ref<Shader> Create(path p, const ShaderCreateConfig& createConfig);

		void bind() const;		// bind shader.
		void reset();			// delete shader.

		// Get the uniform location with the given ID
		i32 GetUniformLocation(str name);

		// Set a uniform.
		void SetTexture(const str& name, u32 texture_ID, u8 texture_unit);
		void SetCubeMap(const str& name, u32 texture_ID);
		void SetBool(const str& name, bool value);
		void SetInt(const str& name, u32 value);
		void SetInt(const str& name, i32 value);
		void SetFloat(const str& name, f32 value);
		void SetVec2(const str& name, f32 x, f32 y);
		void SetVec2(const str& name, vec2 vector);
		void SetVec3(const str& name, f32 x, f32 y, f32 z);
		void SetVec3(const str& name, vec3 vector);
		void SetVec4(const str& name, f32 x, f32 y, f32 z, f32 w);
		void SetVec4(const str& name, vec4 vector);
		void SetMat4(const str& name, mat4 value);

	private:
		static bool checkCompileStatus(u32 object, ShaderStage stage);
		static bool checkLinkStatus(u32 object);

	private:
		Type m_type = Type::STANDARD;
		u32 id = 0;				// the OpenGL shader ID.
		std::unordered_map<str, i32> m_uniformLocationCache;
	};

} // MK