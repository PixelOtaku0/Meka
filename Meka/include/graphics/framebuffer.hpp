#pragma once

#include <core.hpp>
#include <graphics/texture.hpp>

namespace mk {

    struct FrameBufferCreateConfig {
        bool depthTexture = false;
        u32 width = 1;
        u32 height = 1;
        TextureFormat depthAttachment = TextureFormat::NONE;
        std::vector<TextureFormat> colorAttachments;
    };

    class FrameBuffer {
        friend class Renderer;

        // Construct through create().
        FrameBuffer();

    public:
        static Ref<FrameBuffer> create();

        void setData(const FrameBufferCreateConfig& createConfig);
        void resize(u32 width, u32 height);
        void tryResize(u32 width, u32 height);
        void del();

        u32 getColorAttachmentID(u32 index = 0) const;
        u32 getDepthAttachemntID() const;

        std::vector<u8> readPixels(u32 x, u32 y, u32 w, u32 h, u32 index = 0);

        u32 getWidth() const;
        u32 getHeight() const;
        u32 getHandle() const;

    private:
        void deleteAttachments();

    private:
        bool m_hasDepthTexture = false;
        u32 m_handle = 0;
        u32 m_width = 0;
        u32 m_height = 0;
        TextureFormat m_depthAttachmentFormat = TextureFormat::NONE;
        std::vector<TextureFormat> m_colorAttachmentFormats;
        u32 m_depthAttachment = 0;
        std::vector<u32> m_colorAttachments;
    };

} // namespace mk
