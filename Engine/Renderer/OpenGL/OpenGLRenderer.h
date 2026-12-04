#pragma once
#include "../../Core/Window.h"
#include <GL/glew.h>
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

    class OpenGLRenderer : public IRenderer {
    public:
        void init(Window* window) override;
        void shutdown() override;

        void beginFrame() override;
        void endFrame() override;

        void clear(float r, float g, float b, float a) override;

    private:
        Window* m_window = nullptr;
        GLuint m_vao = 0;
        GLuint m_vbo = 0;
        GLuint m_shaderProgram = 0;

        void initOpenGL();
        void compileShaders();
        void createTriangle();
    };

} // namespace MyEngine