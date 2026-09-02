#include <graphics/state.hpp>
#include <graphics/framebuffer.hpp>

#include <glad/glad.h>

namespace mk {

	static struct GLState {

		u32 boundFrameReadBuffer = 0;
		u32 boundFrameDrawBuffer = 0;

	} state;


    void bindFrameBuffer(FrameBuffer& frameBuffer, FrameBufferUsage usage) {
		u32 handle = frameBuffer.getHandle();

		switch (usage) {

			case FrameBufferUsage::READ:
				if (state.boundFrameReadBuffer != handle) {
					glBindFramebuffer(GL_READ_FRAMEBUFFER, handle);
					state.boundFrameReadBuffer = handle;
				}
				break;

			case FrameBufferUsage::DRAW:
				if (state.boundFrameDrawBuffer != handle) {
					glBindFramebuffer(GL_DRAW_FRAMEBUFFER, handle);
					state.boundFrameDrawBuffer = handle;
				}
				break;

			case FrameBufferUsage::READ_AND_DRAW:
				if (state.boundFrameReadBuffer != handle) {
					glBindFramebuffer(GL_READ_FRAMEBUFFER, handle);
					state.boundFrameReadBuffer = handle;
				}
				if (state.boundFrameDrawBuffer != handle) {
					glBindFramebuffer(GL_DRAW_FRAMEBUFFER, handle);
					state.boundFrameDrawBuffer = handle;
				}
				break;

			default: break;
		}
	}
	void unbindFrameBuffer(FrameBufferUsage usage) {
		u32 handle = 0;

		switch (usage) {

			case FrameBufferUsage::READ:
				if (state.boundFrameReadBuffer != handle) {
					glBindFramebuffer(GL_READ_FRAMEBUFFER, handle);
					state.boundFrameReadBuffer = handle;
				}
				break;

			case FrameBufferUsage::DRAW:
				if (state.boundFrameDrawBuffer != handle) {
					glBindFramebuffer(GL_DRAW_FRAMEBUFFER, handle);
					state.boundFrameDrawBuffer = handle;
				}
				break;

			case FrameBufferUsage::READ_AND_DRAW:
				if (state.boundFrameReadBuffer != handle) {
					glBindFramebuffer(GL_READ_FRAMEBUFFER, handle);
					state.boundFrameReadBuffer = handle;
				}
				if (state.boundFrameDrawBuffer != handle) {
					glBindFramebuffer(GL_DRAW_FRAMEBUFFER, handle);
					state.boundFrameDrawBuffer = handle;
				}
				break;

			default: break;
		}
	}

} // mk