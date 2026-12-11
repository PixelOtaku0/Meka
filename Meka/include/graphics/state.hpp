#pragma once

#include <core.hpp>

namespace mk {

    // TODO: add some state management for the Shader and Texture classes

    // This tells the GPU how a particular `FrameBuffer` will be used when it is bound
    enum class FrameBufferUsage : u8 {
        READ,
        WRITE,
        READ_AND_WRITE
    };

    
	// Bind a user defined `FrameBuffer` for rendering
	void bindFrameBuffer(Ref<class FrameBuffer> frameBuffer, FrameBufferUsage usage = FrameBufferUsage::READ_AND_WRITE);

    /*
        Get a reference to the current bound frame buffer.
        
        Note:
            - this call returns 'nullptr' for the default frame buffer
            - passing in `FrameBufferUsage::READ_AND_WRITE` for the usage is undefined behaviour
            because one could have 2 `FrameBuffer`s bound for `READ` and `WRITE` at the same time.
    */
    Ref<class FrameBuffer> getBoundFrameBuffer(FrameBufferUsage usage = FrameBufferUsage::WRITE);

	// Bind the default `FrameBuffer` for rendering
	void unbindFrameBuffer(FrameBufferUsage usage = FrameBufferUsage::READ_AND_WRITE);


    // Bind a Vertex Array Buffer Object
    void bindVertexArray(Ref<class VertexArray> vao);

    // Get the currently bound Vertex Array Buffer Object. Note: this returns 'nullptr' if there is nothing bound
    Ref<class VertexArray> getBoundVertexArray();

    // Unbind a Vertex Array Buffer Object
    void unbindVertexArray();


    // Bind a Vertex Buffer Object
    void bindVertexBuffer(Ref<class VertexBuffer> vbo);

    // Get the currently bound Vertex Buffer Object. Note: this returns 'nullptr' if there is nothing bound
    Ref<class VertexBuffer> getBoundVertexBuffer();

    // Unbind a Vertex Buffer Object
    void unbindVertexBuffer();


    // Bind a Index Buffer Object
    void bindIndexBuffer(Ref<class IndexBuffer> ibo);

    // Get the currently bound Index Buffer Object. Note: this returns 'nullptr' if there is nothing bound
    Ref<class IndexBuffer> getBoundIndexBuffer();

    // Unbind a Index Buffer Object
    void unbindIndexBuffer();

} // mk
