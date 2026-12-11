#include <glad/glad.h>

#include <limits>
#include <cstddef>

#include <utils.hpp>
#include <graphics/state.hpp>
#include <graphics/framebuffer.hpp>
#include <graphics/texture.hpp>

namespace mk {

    FrameBuffer::FrameBuffer() {
        glGenFramebuffers(1, &m_handle);
    }

    Ref<FrameBuffer> FrameBuffer::create() {
        return std::shared_ptr<FrameBuffer>(new FrameBuffer);
    }

    void FrameBuffer::setData(const FrameBufferCreateConfig& createConfig) {
        // Delete using the OLD attachment configuration. In particular, the
        // depth attachment's old storage type must be known before changing
        // m_hasDepthTexture or m_depthAttachmentFormat.
        deleteAttachments();

        m_width = createConfig.width;
        m_height = createConfig.height;
        m_hasDepthTexture = createConfig.depthTexture;
        m_depthAttachmentFormat = createConfig.depthAttachment;
        m_colorAttachmentFormats = createConfig.colorAttachments;

        resize(createConfig.width, createConfig.height);
    }

    void FrameBuffer::del() {
        if (m_handle == 0)
            return;

        // Keep the state manager in sync while the wrapper itself is still alive.
        const auto read = getBoundFrameBuffer(FrameBufferUsage::READ);
        if (read.get() == this) unbindFrameBuffer(FrameBufferUsage::READ);

        const auto draw = getBoundFrameBuffer(FrameBufferUsage::WRITE);
        if (draw.get() == this) unbindFrameBuffer(FrameBufferUsage::WRITE);

        deleteAttachments();
        glDeleteFramebuffers(1, &m_handle);
        m_handle = 0;
        m_width = 0;
        m_height = 0;
    }

    void FrameBuffer::deleteAttachments() {
        if (m_handle == 0)
            return;

        if (m_depthAttachment != 0) {
            if (m_hasDepthTexture) {
                glDeleteTextures(1, &m_depthAttachment);
            }
            else {
                glDeleteRenderbuffers(1, &m_depthAttachment);
            }

            m_depthAttachment = 0;
        }

        if (!m_colorAttachments.empty()) {
            glDeleteTextures(static_cast<GLsizei>(m_colorAttachments.size()), m_colorAttachments.data());
            m_colorAttachments.clear();
        }
    }

    void FrameBuffer::resize(u32 width, u32 height) {
        if (m_handle == 0)
            return;

        deleteAttachments();

        // Save the actual OpenGL bindings rather than relying solely on the
        // engine cache. This also preserves bindings made through raw GL calls.
        GLint previousReadFramebuffer = 0;
        GLint previousDrawFramebuffer = 0;
        GLint previousTexture2D = 0;
        GLint previousRenderbuffer = 0;
        glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &previousReadFramebuffer);
        glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &previousDrawFramebuffer);
        glGetIntegerv(GL_TEXTURE_BINDING_2D, &previousTexture2D);
        glGetIntegerv(GL_RENDERBUFFER_BINDING, &previousRenderbuffer);

        // GL_FRAMEBUFFER binds both read and draw targets.
        glBindFramebuffer(GL_FRAMEBUFFER, m_handle);

        m_width = width;
        m_height = height;

        std::vector<GLenum> drawBuffers;
        drawBuffers.reserve(m_colorAttachmentFormats.size());

        // Create and attach color textures.
        for (u32 i = 0; i < static_cast<u32>(m_colorAttachmentFormats.size()); ++i) {
            const TextureFormat colorAttachment = m_colorAttachmentFormats[i];
            const TextureOpts info = MapInternal(colorAttachment);

            GLuint texID = 0;
            glGenTextures(1, &texID);
            glBindTexture(GL_TEXTURE_2D, texID);
            glTexImage2D(
                GL_TEXTURE_2D,
                0,
                info.internalFormat,
                static_cast<GLsizei>(m_width),
                static_cast<GLsizei>(m_height),
                0,
                info.generalFormat,
                info.dataType,
                nullptr
            );

            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

            // TODO: get rid of this and replace it with the new texture swizzle stuff I added to the Texture class
            if (colorAttachment == TextureFormat::R) {
                const GLint swizzle[4] = { GL_RED, GL_RED, GL_RED, GL_ONE };
                glTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_RGBA, swizzle);
            }

            m_colorAttachments.push_back(texID);
            glFramebufferTexture2D(
                GL_FRAMEBUFFER,
                GL_COLOR_ATTACHMENT0 + i,
                GL_TEXTURE_2D,
                texID,
                0
            );
            drawBuffers.push_back(GL_COLOR_ATTACHMENT0 + i);
        }

        // Create and attach the depth attachment, if requested.
        if (m_depthAttachmentFormat != TextureFormat::NONE) {
            const TextureOpts info = MapInternal(m_depthAttachmentFormat);
            const GLenum depthTarget = (m_depthAttachmentFormat == TextureFormat::D32) ? GL_DEPTH_ATTACHMENT : GL_DEPTH_STENCIL_ATTACHMENT;

            if (!m_hasDepthTexture) {
                glGenRenderbuffers(1, &m_depthAttachment);
                glBindRenderbuffer(GL_RENDERBUFFER, m_depthAttachment);
                glRenderbufferStorage(GL_RENDERBUFFER,
                    info.internalFormat,
                    static_cast<GLsizei>(m_width),
                    static_cast<GLsizei>(m_height)
                );
                glFramebufferRenderbuffer(
                    GL_FRAMEBUFFER,
                    depthTarget,
                    GL_RENDERBUFFER,
                    m_depthAttachment
                );
            }
            else {
                glGenTextures(1, &m_depthAttachment);
                glBindTexture(GL_TEXTURE_2D, m_depthAttachment);
                glTexImage2D(
                    GL_TEXTURE_2D,
                    0,
                    info.internalFormat,
                    static_cast<GLsizei>(m_width),
                    static_cast<GLsizei>(m_height),
                    0,
                    info.generalFormat,
                    info.dataType,
                    nullptr
                );

                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

                glFramebufferTexture2D(
                    GL_FRAMEBUFFER,
                    depthTarget,
                    GL_TEXTURE_2D,
                    m_depthAttachment,
                    0
                );
            }
        }

        if (!drawBuffers.empty()) {
            glDrawBuffers(static_cast<GLsizei>(drawBuffers.size()), drawBuffers.data());
        }
        else {
            // Depth-only FBOs must not target a color attachment.
            glDrawBuffer(GL_NONE);
            glReadBuffer(GL_NONE);
        }

        const GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
        if (status != GL_FRAMEBUFFER_COMPLETE) {
            str errMsg = "FrameBuffer incomplete; ";

            switch (status) {
            case GL_FRAMEBUFFER_INCOMPLETE_ATTACHMENT:
                errMsg += "Incomplete attachment!";
                break;
            case GL_FRAMEBUFFER_INCOMPLETE_MISSING_ATTACHMENT:
                errMsg += "Missing attachment!";
                break;
            case GL_FRAMEBUFFER_UNSUPPORTED:
                errMsg += "Unsupported attachment!";
                break;
            default:
                errMsg += "Could not determine error type!";
                break;
            }
            MK_ASSERT(0, "FrameBuffer", "{}", errMsg);
        }

        // Restore unrelated state and the exact read/draw framebuffer bindings.
        glBindTexture(GL_TEXTURE_2D, static_cast<GLuint>(previousTexture2D));
        glBindRenderbuffer(GL_RENDERBUFFER, static_cast<GLuint>(previousRenderbuffer));
        glBindFramebuffer(GL_READ_FRAMEBUFFER, static_cast<GLuint>(previousReadFramebuffer));
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, static_cast<GLuint>(previousDrawFramebuffer));
    }

    void FrameBuffer::tryResize(u32 width, u32 height) {
        if ((m_width == width && m_height == height) || (width == 0 && height == 0)) return;
        resize(width, height);
    }

    u32 FrameBuffer::getColorAttachmentID(u32 index) const {
        if (m_handle == 0)
            return 0;

        MK_ASSERT(index < m_colorAttachments.size(),
            "FrameBuffer",
            "Color attachment index is out of bounds. The FrameBuffer has {} color attachments",
            m_colorAttachments.size()
        );

        if (index >= m_colorAttachments.size()) return 0;

        return m_colorAttachments[index];
    }

    u32 FrameBuffer::getDepthAttachemntID() const {
        if (m_handle == 0)
            return 0;

        MK_ASSERT(m_depthAttachmentFormat != TextureFormat::NONE, "FrameBuffer", "FrameBuffer has no depth attachment");

        return m_depthAttachment;
    }

    std::vector<u8> FrameBuffer::readPixels(u32 x, u32 y, u32 w, u32 h, u32 index) {
        if (m_handle == 0)
            return {};

        MK_ASSERT(index < m_colorAttachments.size() && index < m_colorAttachmentFormats.size(), "FrameBuffer", "Color attachment index is out of bounds. The FrameBuffer has {} color attachments", m_colorAttachments.size());
        
        if (index >= m_colorAttachments.size() || index >= m_colorAttachmentFormats.size()) return {};

        const TextureOpts info = MapInternal(m_colorAttachmentFormats[index]);
        const u64 pixelCount = static_cast<u64>(w) * static_cast<u64>(h);
        if (info.size != 0 && pixelCount > (std::numeric_limits<std::size_t>::max() / info.size)) {
            MK_ASSERT(0, "FrameBuffer", "Requested pixel readback is too large");
            return {};
        }

        std::vector<u8> data(static_cast<size_t>(info.size * pixelCount), 0);

        GLint previousReadFramebuffer = 0;
        GLint previousPackAlignment = 4;
        glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &previousReadFramebuffer);
        glGetIntegerv(GL_PACK_ALIGNMENT, &previousPackAlignment);

        glBindFramebuffer(GL_READ_FRAMEBUFFER, m_handle);
        // GL_READ_BUFFER is stored per framebuffer. Preserve this FBO's
        // selection as well as the previous framebuffer binding.
        GLint previousThisFramebufferReadBuffer = GL_NONE;
        glGetIntegerv(GL_READ_BUFFER, &previousThisFramebufferReadBuffer);
        glReadBuffer(GL_COLOR_ATTACHMENT0 + index);

        // Tight rows make the destination byte count predictable for formats
        // such as single-channel R8 textures whose row size isn't 4-byte aligned.
        glPixelStorei(GL_PACK_ALIGNMENT, 1);
        glReadPixels(
            static_cast<GLint>(x),
            static_cast<GLint>(y),
            static_cast<GLsizei>(w),
            static_cast<GLsizei>(h),
            info.generalFormat,
            info.dataType,
            data.data()
        );

        glPixelStorei(GL_PACK_ALIGNMENT, previousPackAlignment);
        glReadBuffer(static_cast<GLenum>(previousThisFramebufferReadBuffer));
        glBindFramebuffer(GL_READ_FRAMEBUFFER, static_cast<GLuint>(previousReadFramebuffer));

        return data;
    }

    u32 FrameBuffer::getWidth() const {
        return m_width;
    }

    u32 FrameBuffer::getHeight() const {
        return m_height;
    }

    u32 FrameBuffer::getHandle() const {
        return m_handle;
    }

} // namespace mk
