#include "../Engine/Core/Window.h"
#include "../Engine/Renderer/OpenGL/OpenGLRenderer.h"
#include <iostream>

using namespace MyEngine;

int main() {
    try {
        // спавн окошка в 800x600 пикселёнОчек
        Window window(800, 600, "MyDarkDumplingEngine: beta_alpha");
        auto renderer = IRenderer::create(RenderAPI::OpenGL);
        renderer->init(&window);

        OpenGLRenderer* glRenderer = dynamic_cast<OpenGLRenderer*>(renderer.get());
        Camera* camera = glRenderer->getCamera();

        bool firstMouse = true;
        float lastX = 0.0f, lastY = 0.0f;

        std::cout << "Window created. Press ESC to exit or WASD - move, Mouse - look." << std::endl;

        // да будэ действие и рендер
        while (window.isOpen()) {
            window.pollEvents();

            //двигай мэшкэ :)
            if (window.isMouseCaptured()) {
                float xpos = window.getMouseX();
                float ypos = window.getMouseY();

                if (firstMouse) {
                    lastX = xpos;
                    lastY = ypos;
                    firstMouse = false;
                }

                float xoffset = xpos - lastX;
                float yoffset = lastY - ypos;
                lastX = xpos;
                lastY = ypos;

                camera->processMouse(xoffset, yoffset);
            }

            //тыкать клавишэ
            if (window.isKeyPressed(SDL_SCANCODE_W)) camera->processKeyboard(0, 0.016f);
            if (window.isKeyPressed(SDL_SCANCODE_S)) camera->processKeyboard(1, 0.016f);
            if (window.isKeyPressed(SDL_SCANCODE_A)) camera->processKeyboard(2, 0.016f);
            if (window.isKeyPressed(SDL_SCANCODE_D)) camera->processKeyboard(3, 0.016f);

            renderer->beginFrame();
            renderer->clear(0.7f, 0.5f, 0.2f, 1.0f);
            renderer->endFrame();
        }

        renderer->shutdown();

        std::cout << "Window closed. sps za vnimanie" << std::endl;

    }
    catch (const std::exception& e) {
        std::cerr << "pizdec (error): " << e.what() << std::endl;
        return 1; // верни 1 (ошибка), если что-то пошло по пизде
    }

    return 0; // верни 0 (повезло повезло)
}