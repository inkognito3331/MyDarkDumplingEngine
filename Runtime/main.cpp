//временный, позже будет переписан
#include "../Engine/Core/Window.h"
#include <iostream>

using namespace MyEngine;

int main() {
    try {
        // 1. Создаём окно 800x600
        Window window(800, 600, "MyDarkDumplingEngine - Тест окна");

        std::cout << "Окно создано! Нажми ESC или крестик для выхода." << std::endl;

        // 2. Главный цикл
        while (window.isOpen()) {
            // Опрос событий (нажатия клавиш)
            window.pollEvents();

            // Пока рендерера нет, просто меняем буферы, чтобы экран не завис
            window.swapBuffers();
        }

        std::cout << "Окно закрыто. Программа завершена." << std::endl;

    }
    catch (const std::exception& e) {
        std::cerr << "КРИТИЧЕСКАЯ ОШИБКА: " << e.what() << std::endl;
        return 1; // Возвращаем 1 (ошибка), если что-то пошло не так
    }

    return 0; // Возвращаем 0 (успех)
}