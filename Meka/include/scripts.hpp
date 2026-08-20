#pragma once

#include "scene.hpp"

namespace mk {

	// Base class for all Meka scripts.
	class Script {
		friend class Scene;
	public:
		Script() = default;
		virtual ~Script() = default;

		// Get a component.
		template<typename T>
		T& GetComponent() {
			return m_entity.GetComponent<T>();
		}

	// protected:
		virtual void OnCreate();					// called when the script is bound to the entity
		virtual void OnDestroy();					// calles when the script is detached from entity.
		virtual void OnUpdate(f32 dt);				// called once every frame

	private:
		Entity m_entity = {};
	};

} // mk