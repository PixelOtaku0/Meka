#pragma once

#include "config.hpp"
#include "camera.hpp"
#include "assets.hpp"
#include "model.hpp"

namespace MK {

	// A structure representing a command to draw a single mesh.
	struct DrawCmd {
		AssetHandle handle = {};								// The asset handle of the model.
	};


	// A renderer for 3D models and meshes.
	class Renderer {
	public:
		Renderer();

		void begin(const mat4& Proj, const mat4& View);			// begin render data collection for the frame.
		void end();												// end renderer data collection and draw.

		void submit(AssetHandle handle, vec3 position) const;	// submit a handle model for rendering.

	private:
		AssetHandle ModelShader = {};							// A handle to the model shader.

		mat4 m_proj = mat4(1.0f);								// The camera's projection matrix.
		mat4 m_view = mat4(1.0f);								// The camera's view matrix.

		std::vector<DrawCmd> drawCommands;						// Stores commands collected during a frame to draw models
	};

} // MK