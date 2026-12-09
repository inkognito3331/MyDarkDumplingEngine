#pragma once
#include <SDL3/SDL.h>
#include <string>

namespace MyEngine {

    class Window {
    public:
        // Конструктор: создаёт окно заданного размера с заголовком
        Window(int width, int height, const std::string& title);

        // Деструктор: очищает ресурсы при закрытии
        ~Window();

        // Запрещаем копирование окна
        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        // Проверяет, открыто ли окно ещё
        bool isOpen() const;

        // Обрабатывает события (нажатия клавиш, закрытие окна)
        void pollEvents();

        // Меняет буферы экрана (показывает нарисованное)
        void swapBuffers();

        // Возвращает указатель на SDL-окно
        SDL_Window* getSDLWindow() const { return m_window; }

        bool isMouseCaptured() const { return m_mouseCaptured; }
        float getMouseX() const { return m_mouseX; }
        float getMouseY() const { return m_mouseY; }
        bool isKeyPressed(int key) const;

    private:
        SDL_Window* m_window = nullptr;      //указатель на SDL-окно
        SDL_GLContext m_glContext = nullptr; //контекст опенгл
        bool m_isOpen = true;                //флаг открыто ли окошко
        bool m_mouseCaptured = false;
        float m_mouseX = 0.0f, m_mouseY = 0.0f;
    };

} // namespace MyEngine