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

    private:
        SDL_Window* m_window = nullptr;      //указатель на SDL-окно
        SDL_GLContext m_glContext = nullptr; //контекст опенгл
        bool m_isOpen = true;                //флаг открыто ли окошко
    };

} // namespace MyEngine