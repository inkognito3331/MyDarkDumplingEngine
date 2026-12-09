#include "Window.h"
#include <iostream>
#include <stdexcept>

namespace MyEngine {

	//хуярим конструктор который создаёт окно и опенгл контекст
	Window::Window(int width, int height, const std::string& title) {
		//инициализация sdl (видео и события)
		if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS)) {
			throw std::runtime_error("Failed to initialize SDL: " + std::string(SDL_GetError()));
		}

		//настройка опенгл до создания окна
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 6);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
		SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
		SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

		//заветное создание окна
		m_window = SDL_CreateWindow(
			title.c_str(),
			width, height,
			SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE
		);

		if (!m_window) {
			throw std::runtime_error("Failed to create window: " + std::string(SDL_GetError()));
		}

		//создание опенгл контекста
		m_glContext = SDL_GL_CreateContext(m_window);
		if (!m_glContext) {
			throw std::runtime_error("Failed to create GL context: " + std::string(SDL_GetError()));
		}

		//вертикальная синхронизация
		SDL_GL_SetSwapInterval(1);

		std::cout << "Window created: " << width << "x" << height << std::endl;
	}

	//деструктор (очистка после закрытия)
	Window::~Window() {
		if (m_glContext) {
			SDL_GL_DestroyContext(m_glContext);
		}
		if (m_window) {
			SDL_DestroyWindow(m_window);
		}
		SDL_Quit();
	}

	//проверка открыто ли окно
	bool Window::isOpen() const {
		return m_isOpen;
	}

	bool Window::isKeyPressed(int key) const {
		const bool* state = SDL_GetKeyboardState(nullptr);
		if (!state) return false;
		return state[key];
	}

	//опрашиваем sdl на события (закрытие окна, нажатие escape)
	void Window::pollEvents() {
		SDL_Event event;
		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_EVENT_QUIT) {
				m_isOpen = false;
			}
			if (event.type == SDL_EVENT_KEY_DOWN) {
				if (event.key.key == SDLK_ESCAPE) {
					m_isOpen = false;
				}
			}
			if (event.type == SDL_EVENT_MOUSE_MOTION) {
				m_mouseX = event.motion.x;
				m_mouseY = event.motion.y;
			}
			if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
				m_mouseCaptured = true;
				SDL_SetWindowRelativeMouseMode(m_window, true);
			}
			if (event.type == SDL_EVENT_MOUSE_BUTTON_UP) {
				m_mouseCaptured = false;
				SDL_SetWindowRelativeMouseMode(m_window, false);
			}
		}
	}

	//меняем задний буфер на передний (показываем то что нарисовали)
	void Window::swapBuffers() {
		SDL_GL_SwapWindow(m_window);
	}

} // namespace MyEngine