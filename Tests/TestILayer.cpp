#include "TestLayer.hpp"
#include <random>

namespace MK {


	static u64 seed = 0;
	static std::mt19937 gen = std::mt19937(seed);

	struct Room {
		ivec2 pos = { 0, 0 };
		ivec2 size = { 1, 1 };
		vec4 color = { 0.0f, 0.0f, 0.0f, 1.0f };
	};

	static std::array<Room, 5> rooms = {
		Room({ 0, 0 }, { 100, 100 }, { 0.5f, 0.0f, 0.5f, 1.0f }),
		Room({ 0, 0 }, { 80, 100 }, { 0.1f, 0.7f, 0.0f, 1.0f }),
		Room({ 0, 0 }, { 60, 60 }, { 2.0f, 0.0f, 0.0f, 1.0f }),
		Room({ 0, 0 }, { 60, 100 }, { 0.8f, 0.4f, 0.0f, 1.0f }),
		Room({ 0, 0 }, { 80, 80 }, { 0.0f, 0.2f, 0.9f, 1.0f }),
	};

	struct Corridor {
		ivec2 p0 = { 0, 0 };
		ivec2 p1 = { 0, 0 };
		ivec2 p2 = { 0, 0 };
	};

	class BSPNode {
	public:

		bool isRoom = false;			// is the current node a corridor?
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

				// randomization
				f64 o = 0.3;
				std::uniform_real_distribution<f64> d0(o, (1.0 - o));
				f64 weight = d0(gen);

				std::bernoulli_distribution d1(0.5);
				bool vertical = d1(gen);

				// partition space for nodes based on a weight
				if (vertical) {
					node->left = BuildTree(x, y, static_cast<i32>(w * weight), h, depth - 1);
					node->right = BuildTree(x + static_cast<i32>(w * weight), y, static_cast<i32>(w * (1.0f - weight)), h, depth - 1);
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
				left->Draw(ui);
				right->Draw(ui);

				UI::Widget::Style s = {};
				s.color = { 0.05f, 0.05f, 0.05f, 1.0f };
				s.rounding = 0.0f;

				f32 a = 10.0f;

				if (left->isRoom && right->isRoom) {

					// draw line 1
					if (corridor.p0.x == corridor.p1.x) {
						f32 height = corridor.p1.y - corridor.p0.y;

						if (height >= 0.0f) {
							ui.quad({ (f32)corridor.p0.x - a / 2.0f, (f32)corridor.p0.y, a, height }, s);
						}
						else {
							ui.quad({ (f32)corridor.p0.x - a / 2.0f + height, (f32)corridor.p0.y, a, std::fabs(height) }, s);
						}
					}
					else {
						f32 width = corridor.p1.x - corridor.p0.x;

						if (width >= 0.0f) {
							ui.quad({ (f32)corridor.p0.x, (f32)corridor.p0.y - a / 2.0f, width, a }, s);
						}
						else {
							ui.quad({ (f32)corridor.p0.x, (f32)corridor.p0.y - a / 2.0f + width, std::fabs(width), a }, s);
						}
					}


					// draw line 2
					if (corridor.p1.x == corridor.p2.x) {
						f32 height = corridor.p2.y - corridor.p1.y;

						if (height >= 0.0f) {
							ui.quad({ (f32)corridor.p1.x - a / 2.0f, (f32)corridor.p1.y, a, height }, s);
						}
						else {
							ui.quad({ (f32)corridor.p1.x - a / 2.0f + height, (f32)corridor.p1.y, a, std::fabs(height) }, s);
						}
					}
					else {
						f32 width = corridor.p2.x - corridor.p1.x;

						if (width >= 0.0f) {
							ui.quad({ (f32)corridor.p1.x, (f32)corridor.p1.y - a / 2.0f, width, a }, s);
						}
						else {
							ui.quad({ (f32)corridor.p1.x, (f32)corridor.p1.y - a / 2.0f + width, std::fabs(width), a }, s);
						}
					}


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

			// get random room
			std::uniform_int_distribution<i32> d0(0, 4);
			room = rooms[d0(gen)];

			// place room in a random position in the BSPNode area
			std::uniform_real_distribution<f64> d1(0.0, 1.0);
			room.pos.x = pos.x + 2 + static_cast<i32>((size.x - room.size.x - 4) * d1(gen));
			room.pos.y = pos.y + 2 + static_cast<i32>((size.y - room.size.y - 4) * d1(gen));

			isRoom = true;
		}

		void makeCorridor() {

			// get the start, end, and turning points of the corridor
			corridor.p0 = { left->room.pos.x + left->room.size.x / 2, left->room.pos.y + left->room.size.y / 2 };
			corridor.p2 = { right->room.pos.x + right->room.size.x / 2, right->room.pos.y + right->room.size.y / 2 };

			// pick random turning direction
			std::bernoulli_distribution d0(0.5);
			corridor.p1 = (d0(gen)) ? ivec2(corridor.p0.x, corridor.p2.y) : ivec2(corridor.p2.x, corridor.p0.y);

			isRoom = false;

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