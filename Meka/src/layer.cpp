#include <layer.hpp>

namespace MK {

	//====> LayerStack
	void LayerStack::pushLayer(Ref<Layer> layer) {
		if (m_layerInsertIndex <= m_layers.size()) {
			m_layers.insert(m_layers.begin() + m_layerInsertIndex, layer);
		}
	}
	void LayerStack::popLayer(Ref<Layer> layer) {
		auto it = std::find(m_layers.begin(), m_layers.end(), layer);

		if (it != m_layers.end()) {
			m_layers.erase(it);
			m_layerInsertIndex--;
		}
	}


	void LayerStack::pushOverlay(Ref<Layer> layer) {
		m_layers.push_back(layer);
	}
	void LayerStack::popOverlay(Ref<Layer> layer) {
		auto it = std::find(m_layers.begin(), m_layers.end(), layer);

		if (it != m_layers.end()) {
			m_layers.erase(it);
		}
	}


	void LayerStack::clear() {
		for (auto& layer : m_layers) {
			layer->OnDetach();
		}

		std::cout << "detachted layers\n";
		m_layerInsertIndex = 0;
		std::cout << "destroying layer stack\n";
		m_layers.clear();
		std::cout << "finished clearing layer stack\n";
	}

} // MK