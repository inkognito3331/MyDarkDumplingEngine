#include "../Engine/Core/Window.h"
#include "../Engine/Renderer/IRenderer.h"
#include <iostream>

using namespace MyEngine;

int main() {
    try {
        // спавн окошка в 800x600 пикселЄнќчек
        Window window(800, 600, "MyDarkDumplingEngine: beta_alpha");
        auto renderer = IRenderer::create(RenderAPI::OpenGL);
        renderer->init(&window);

        std::cout << "Window created. Press ESC to exit" << std::endl;

        // да будэ действие и рендер
        while (window.isOpen()) {
            window.pollEvents();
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