#include <graphics/state.hpp>
#include <graphics/buffers.hpp>
#include <graphics/vertexArray.hpp>
#include <graphics/framebuffer.hpp>
#include <utils.hpp>

#include <glad/glad.h>

namespace mk {

	// static state related to state management
	static struct GLState {

		WeakRef<VertexArray>	boundVertexArrayBuffer = {};	// a weak ref to the currently bound `VertexArray`
		WeakRef<VertexBuffer>	boundVertexBuffer = {};			// a weak ref to the currently bound `VertexBuffer`
		WeakRef<IndexBuffer>	boundIndexBuffer = {};			// a weak ref to the currently bound `IndexBuffer`

		WeakRef<FrameBuffer>	boundFrameReadBuffer = {};		// a weak reference to the currently bound `FrameBuffer` object, bound for READ usage
		WeakRef<FrameBuffer>	boundFrameDrawBuffer = {};		// a weak reference to the currently bound `FrameBuffer` object, bound for Write usage

	} state;


    void bindFrameBuffer(Ref<FrameBuffer> frameBuffer, FrameBufferUsage usage) {

		if (!frameBuffer) return;
		u32 handle = frameBuffer->getHandle();

		switch (usage) {

			case FrameBufferUsage::READ:
				if (state.boundFrameReadBuffer.lock() != frameBuffer) {
					glBindFramebuffer(GL_READ_FRAMEBUFFER, handle);
					state.boundFrameReadBuffer = frameBuffer;
				}
				break;

			case FrameBufferUsage::WRITE:
				if (state.boundFrameDrawBuffer.lock() != frameBuffer) {
					glBindFramebuffer(GL_DRAW_FRAMEBUFFER, handle);
					state.boundFrameDrawBuffer = frameBuffer;
				}
				break;

			case FrameBufferUsage::READ_AND_WRITE:
				if (state.boundFrameReadBuffer.lock() != frameBuffer) {
					glBindFramebuffer(GL_READ_FRAMEBUFFER, handle);
					state.boundFrameReadBuffer = frameBuffer;
				}
				if (state.boundFrameDrawBuffer.lock() != frameBuffer) {
					glBindFramebuffer(GL_DRAW_FRAMEBUFFER, handle);
					state.boundFrameDrawBuffer = frameBuffer;
				}
				break;

			default: break;
		}
	}
	Ref<FrameBuffer> getBoundFrameBuffer(FrameBufferUsage usage) {

		// return the appropriate `FrameBuffer` Ref based on the usage
		switch (usage) {
		case FrameBufferUsage::READ:	return state.boundFrameReadBuffer.lock();	break;
		case FrameBufferUsage::WRITE:	return state.boundFrameDrawBuffer.lock();	break;

		case FrameBufferUsage::READ_AND_WRITE:
			MK_ASSERT(0, "GL State", "passing in 'FrameBufferUsage::READ_AND_WRITE' into mk::getFrameBuffer(...) is invalid behaviour!");
			break;

		default:
			MK_ASSERT(0, "GL State", "an invalid expression was passed into mk::getFrameBuffer(...)");
			break;
		}

		// just to avoid pedantic errors
		return nullptr;
	}
	void unbindFrameBuffer(FrameBufferUsage usage) {

		switch (usage) {

			case FrameBufferUsage::READ:
				if (!state.boundFrameReadBuffer.expired()) {
					glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
					state.boundFrameReadBuffer = {};
				}
				break;

			case FrameBufferUsage::WRITE:
				if (!state.boundFrameDrawBuffer.expired()) {
					glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
					state.boundFrameDrawBuffer = {};
				}
				break;

			case FrameBufferUsage::READ_AND_WRITE:
				if (!state.boundFrameReadBuffer.expired()) {
					glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
					state.boundFrameReadBuffer = {};
				}
				if (!state.boundFrameDrawBuffer.expired()) {
					glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
					state.boundFrameDrawBuffer = {};
				}
				break;

			default: break;
		}
	}
	
	
    void bindVertexArray(Ref<VertexArray> vao) {
		if (!vao) return;

		if (state.boundVertexArrayBuffer.lock() != vao) {
			glBindVertexArray(vao->handle());
			state.boundVertexArrayBuffer = vao;
		}
	}
	Ref<VertexArray> getBoundVertexArray() {
		return state.boundVertexArrayBuffer.lock();
	}
    void unbindVertexArray() {
		if (!state.boundVertexArrayBuffer.expired()) {
			glBindVertexArray(0);
			state.boundVertexArrayBuffer = {};
		}
	}


    void bindVertexBuffer(Ref<VertexBuffer> vbo) {
		if (!vbo) return;

		if (state.boundVertexBuffer.lock() != vbo) {
			glBindBuffer(GL_ARRAY_BUFFER, vbo->handle());
			state.boundVertexBuffer = vbo;
		}
	}
    Ref<VertexBuffer> getBoundVertexBuffer() {
		return state.boundVertexBuffer.lock();
	}
    void unbindVertexBuffer() {
		if (!state.boundVertexArrayBuffer.expired()) {
			glBindBuffer(GL_ARRAY_BUFFER, 0);
			state.boundVertexArrayBuffer = {};
		}
	}


    void bindIndexBuffer(Ref<IndexBuffer> ibo) {
		if (!ibo) return;

		if (state.boundIndexBuffer.lock() != ibo) {
			glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo->handle());
			state.boundIndexBuffer = ibo;
		}
	}
    Ref<IndexBuffer> getBoundIndexBuffer() {
		return state.boundIndexBuffer.lock();
	}
    void unbindIndexBuffer() {
		if (!state.boundIndexBuffer.expired()) {
			glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
			state.boundIndexBuffer = {};
		}
	}

} // mk