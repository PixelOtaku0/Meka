#pragma once

#include <core.hpp>

namespace mk {

    /*
    */
    enum class FrameBufferUsage : u8 {
        READ,
        DRAW,
        READ_AND_DRAW
    };
    
	// Bind a user defined `FrameBuffer` for rendering
	void bindFrameBuffer(class FrameBuffer& frameBuffer, FrameBufferUsage usage = FrameBufferUsage::READ_AND_DRAW);

	// Bind the default `FrameBuffer` for rendering
	void unbindFrameBuffer(FrameBufferUsage usage = FrameBufferUsage::READ_AND_DRAW);

} // mk
