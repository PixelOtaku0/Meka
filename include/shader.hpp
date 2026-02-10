#pragma once

#include <config.hpp>

namespace MK {

	class Shader {
	public:
		Shader() = default;
		~Shader();

		void create_from_src(const char* vert_shader_src, const char* frag_shader_src);
		void create_from_file(const char* vert_shader_path, const char* frag_shader_path);

		void bind() const;
		void reset();

		// Get the uniform location with the given ID
		i32 GetUniformLocation(const str& name) const;

		void SetTexture(const str& name, u32 texture_ID, u8 texture_unit) const;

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
		u32 m_id = 0;
	};

} // MK