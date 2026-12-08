#pragma once

#include <core.hpp>
#include <event.hpp>

namespace mk {

	// A class that contains the logic that the application is to run
	class Layer {
	public:
		Layer() = default;
		virtual ~Layer() = default;

		virtual void OnAttach() {};															// Called when layer is attached.
		virtual void OnDetach() {};															// Called when layer is detached.
		virtual void OnEvent(Event& e) {};													// Called when an event occurs.
		virtual void OnUpdate(f32 dt) {};													// Called every frame.
		virtual void OnUIRender() {};														// Called every frame during UI updates.
	};
	

	// A class that contains and manages the `Layers`
	class LayerStack {
	public:
		LayerStack() = default;

		void pushLayer(Ref<Layer> layer);													// Add a layer to the top of the layerStack.
		void popLayer(Ref<Layer> layer);													// Pop a layer from the top of the layerStack.
		void pushOverlay(Ref<Layer> layer);													// Add an overlay to the top of the layerStack.
		void popOverlay(Ref<Layer> layer);													// Pop an overlay from the top of the layerStack.
		void clear();																		// Clear layerStack.
		
		inline std::vector<Ref<Layer>>::iterator begin() { return m_layers.begin(); }		// Get an iterator to the first item in the layer array.
		inline std::vector<Ref<Layer>>::iterator end() { return m_layers.end(); }			// Get an iterator to the last item in the layer array.

	private:
		u64 m_layerInsertIndex = 0;															// use an insert index to avoid iterator invalidation.
		std::vector<Ref<Layer>> m_layers;
	};

} // Mk