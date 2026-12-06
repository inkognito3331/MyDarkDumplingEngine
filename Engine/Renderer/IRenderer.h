#pragma once
#include "../Core/Window.h"
#include <memory>

namespace MyEngine {

    enum class RenderAPI {
        OpenGL,
        Vulkan
    };

    class IRenderer {
    public:
        virtual ~IRenderer() = default;

        virtual void init(Window* window) = 0;
        virtual void shutdown() = 0;

        virtual void beginFrame() = 0;
        virtual void endFrame() = 0;

        virtual void clear(float r, float g, float b, float a) = 0;

        static std::unique_ptr<IRenderer> create(RenderAPI api);
    };

} // namespace MyEngine