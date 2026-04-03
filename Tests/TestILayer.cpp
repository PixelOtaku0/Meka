#include "TestLayer.hpp"
#include <random>

namespace MK {


	static u64 seed = 9674687043;
	static std::mt19937 gen = std::mt19937(seed);

	struct Room {
		ivec2 pos = { 0, 0 };
		ivec2 size = { 1, 1 };
	};

	struct Corridor {
		ivec2 p0 = { 0, 0 };
		ivec2 p1 = { 0, 0 };
		ivec2 p2 = { 0, 0 };
	};

	class BSPNode {
	public:

		bool isRoom = false;			// is the current node a corridor?
		bool connPointResolved = false; // is the connection point resolved?
		bool wasVertical = false;		// was the parent split vertically?
		bool isVertical = false;		// was the parent split vertically?
		ivec2 pos = { 0, 0 };			// the current Node's position
		ivec2 size = { 1, 1 };			// the current node's dimensions
		Room room = {};					// the room
		Corridor corridor = {};			// the corridor
		Ref<BSPNode> left = nullptr;	// the left child node
		Ref<BSPNode> right = nullptr;	// the right child node

		BSPNode() = default;
		BSPNode(ivec2 pos, ivec2 size)
			: pos(pos), size(size) {
		}

		// Generate BSP Tree
		static Ref<BSPNode> BuildTree(i32 x, i32 y, i32 w, i32 h, i32 depth) {

			// create node
			Ref<BSPNode> node = MakeRef<BSPNode>(ivec2(x, y), ivec2(w, h));

			// if we've reached the minimum depth, this is a leaf node.
			if (depth == 0) {
				node->makeRoom();
			}

			// else make a corridor with child nodes as this is not a leaf node.
			else {

				// randomization split weight
				f64 o = 0.4;
				std::uniform_real_distribution<f64> d0(o, (1.0 - o));
				f64 weight = d0(gen);


				// randomize split axis with constraints.
				f32 aspect = (f32)node->size.x / (f32)node->size.y;

				if (aspect > 1.25f) {
					node->isVertical = true;
				}
				else if (aspect < 0.8f) {
					node->isVertical = false;
				}
				else {
					std::bernoulli_distribution d1(0.5);
					node->isVertical = d1(gen);
				}

				// partition space for nodes based on a weight
				if (node->isVertical) {
					node->left = BuildTree(x, y, static_cast<i32>(w * weight), h, depth - 1);
					node->right = BuildTree(x + static_cast<i32>(w * weight), y, static_cast<i32>(w * (1.0f - weight)), h, depth - 1);

					// Set Flag
					node->left->wasVertical = true;
					node->right->wasVertical = true;
				}
				else {
					node->left = BuildTree(x, y, w, static_cast<i32>(h * weight), depth - 1);
					node->right = BuildTree(x, y + static_cast<i32>(h * weight), w, static_cast<i32>(h * (1.0 - weight)), depth - 1);
				}

				node->makeCorridor();
			}

			// return node
			return node;
		}

		// draw the rooms
		void Draw(UI::UIContext& ui) {

			if (isRoom) {
				UI::Widget::Style s = {};
				s.rounding = 0.0f;

				s.color = { 0.2f, 0.2f, 0.2f, 1.0f };
				ui.quad({ (f32)pos.x + 2, (f32)pos.y + 2, (f32)size.x - 4, (f32)size.y - 4 }, s);

				s.color = { 0.05f, 0.05f, 0.05f, 1.0f };
				ui.quad({ (f32)room.pos.x, (f32)room.pos.y, (f32)room.size.x, (f32)room.size.y }, s);
			}


			if (!isRoom) {

				if (left) left->Draw(ui);
				if (right) right->Draw(ui);

				UI::Widget::Style s = {};
				s.color = { 0.05f, 0.05f, 0.05f, 1.0f };
				s.rounding = 0.0f;

				f32 a = 10.0f;

				if (1) {

					// draw corridor
					drawCorridor(ui, corridor.p0, corridor.p1, a, s);
					drawCorridor(ui, corridor.p1, corridor.p2, a, s);

					// Draw start, end, and turning points
					s.rounding = (a - 1.0f) / 2.0f;

					// elbow
					s.color = { 0.0f, 1.0f, 0.0f, 1.0f };
					ui.quad({ (f32)corridor.p1.x - a / 2.0f, (f32)corridor.p1.y - a / 2.0f, a, a }, s);

					// start
					s.color = { 1.0f, 0.0f, 0.0f, 1.0f };
					ui.quad({ (f32)corridor.p0.x - a / 2.0f, (f32)corridor.p0.y - a / 2.0f,  a, a }, s);

					// end
					s.color = { 0.0f, 1.0f, 1.0f, 1.0f };
					ui.quad({ (f32)corridor.p2.x - a / 2.0f, (f32)corridor.p2.y - a / 2.0f,  a, a }, s);

				}

			}

		}

	private:

		void makeRoom() {

			// create room
			room = {};

			// room size constraints.
			i32 minW = static_cast<i32>(size.x * 0.4f);
			i32 minH = static_cast<i32>(size.y * 0.4f);
			i32 maxW = static_cast<i32>(size.x * 0.8f);
			i32 maxH = static_cast<i32>(size.y * 0.8f);

			// generate random room size.
			std::uniform_int_distribution<i32> distW(minW, maxW);
			std::uniform_int_distribution<i32> distH(minH, maxH);
			room.size.x = distW(gen);
			room.size.y = distH(gen);

			// place room in a random position in the BSPNode area
			std::uniform_real_distribution<f64> d1(0.0, 1.0);
			room.pos.x = pos.x + 2 + static_cast<i32>((size.x - room.size.x - 4) * d1(gen));
			room.pos.y = pos.y + 2 + static_cast<i32>((size.y - room.size.y - 4) * d1(gen));

			// room has met all criteria, keep
			isRoom = true;
		}

		void makeCorridor() {

			// get the start, end, and turning points of the corridor
			corridor.p0 = left->getConnectionPoint();
			corridor.p2 = right->getConnectionPoint();
			corridor.p1 = (wasVertical) ? ivec2(corridor.p0.x, corridor.p2.y) : ivec2(corridor.p2.x, corridor.p0.y);

			// Set Flag
			isRoom = false;

		}

		ivec2 getConnectionPoint() {

			// if this node contains a room, the connetion point should be at the center of the room, thus resolve connection point
			if (isRoom) {
				connPointResolved = true;
				return room.pos + (room.size / 2);
			}

			// if this node does not contain a room, the connection point should be the 'ConnectionPoint' of either child if they exist.
			if (left->connPointResolved && right->connPointResolved) {

				// resolve connection point
				connPointResolved = true;

				// since both left and right exist, randomly pick one.
				std::bernoulli_distribution distConnPoint(0.5);
				if (distConnPoint(gen))
					return left->getConnectionPoint();
				else
					return right->getConnectionPoint();

			}
			else {

				// currently, there's no way this will happen
				// resolve connection point
				connPointResolved = true;

				// since one is null, pick the one that is valid
				if (left)
					return left->getConnectionPoint();
				if (right)
					return right->getConnectionPoint();

			}

			// if there's no children just return this Nodes center. currently, there's no way this will happen
			connPointResolved = false;
			return pos + (size / 2);

		}

		void drawCorridor(UI::UIContext& ui, ivec2 p0, ivec2 p1, f32 t, UI::Widget::Style s) {

			// Horizontal
			if (p0.x != p1.x) {
				f32 x = std::min(p0.x, p1.x);
				f32 w = std::abs(p1.x - p0.x) + t;
				ui.quad({ x - t / 2, (f32)p0.y - t / 2, w, t }, s);
			}

			// Vertical
			else {
				f32 y = std::min(p0.y, p1.y);
				f32 h = std::abs(p1.y - p0.y) + t;
				ui.quad({ (f32)p0.x - t / 2, y - t / 2, t, h }, s);
			}
		}
	};


	static Ref<BSPNode> BSPTree = {};


	void TestLayer::OnAttach() {

		// get handles.
		font0 = AssetManager::getHandle("font0");

		// generate BSP Tree
		BSPTree = BSPNode::BuildTree(20, 20, 600, 600, 3);
	}
	void TestLayer::OnDetach() {

	}
	void TestLayer::OnUpdate(f32 dt) {

		if (Input::IsKeyJustPressed(KEY_R)) {
			gen = std::mt19937(seed++);
			BSPTree = BSPNode::BuildTree(20, 20, 600, 600, 3);
		}

		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
	}
	void TestLayer::OnUIRender(UI::UIContext& ui) {
		BSPTree->Draw(ui);
	}

} // MK