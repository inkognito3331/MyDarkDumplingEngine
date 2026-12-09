#include "OpenGLRenderer.h"
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace MyEngine {

    void OpenGLRenderer::init(Window* window) {
        m_window = window;
        initOpenGL();
        m_camera = std::make_unique<Camera>(glm::vec3(0.0f, 0.0f, 3.0f));
        compileShaders();
        createTriangle();
        std::cout << "OpenGL Renderer initialized" << std::endl;
    }

    void OpenGLRenderer::shutdown() {
        glDeleteVertexArrays(1, &m_vao);
        glDeleteBuffers(1, &m_vbo);
        glDeleteProgram(m_shaderProgram);
        std::cout << "OpenGL Renderer shutdown" << std::endl;
    }

    void OpenGLRenderer::initOpenGL() {
        glewExperimental = GL_TRUE;
        GLenum err = glewInit();
        if (err != GLEW_OK) {
            throw std::runtime_error("Failed to initialize GLEW: " + std::string((const char*)glewGetErrorString(err)));
        }
        std::cout << "OpenGL version: " << glGetString(GL_VERSION) << std::endl;
    }

    void OpenGLRenderer::compileShaders() {
        auto readShader = [](const std::string& path) {
            std::cout << "Trying to open: " << path << std::endl;

            std::ifstream file(path);
            if (!file.is_open()) {
                // Попробуем абсолютный путь
                std::string altPath = "E:/MyDarkDumplingEngine/" + path;
                std::cout << "Trying alt path: " << altPath << std::endl;
                file.open(altPath);
                if (!file.is_open()) {
                    throw std::runtime_error("Failed to open shader: " + path);
                }
            }

            std::stringstream ss;
            ss << file.rdbuf();
            std::string content = ss.str();
            std::cout << "Shader loaded, size: " << content.size() << " bytes" << std::endl;
            std::cout << "Content preview: " << content.substr(0, 50) << std::endl;
            return content;
            };

        std::string vertexSrc = readShader("../Shaders/basic.vert");
        std::string fragmentSrc = readShader("../Shaders/basic.frag");

        // Vertex shader
        GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
        const char* vSrc = vertexSrc.c_str();
        glShaderSource(vertexShader, 1, &vSrc, nullptr);
        glCompileShader(vertexShader);

        GLint success;
        glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
        if (!success) {
            char log[512];
            glGetShaderInfoLog(vertexShader, 512, nullptr, log);
            throw std::runtime_error("Vertex shader compile error: " + std::string(log));
        }
        std::cout << "Vertex shader compiled OK" << std::endl;

        // Fragment shader
        GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
        const char* fSrc = fragmentSrc.c_str();
        glShaderSource(fragmentShader, 1, &fSrc, nullptr);
        glCompileShader(fragmentShader);

        glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
        if (!success) {
            char log[512];
            glGetShaderInfoLog(fragmentShader, 512, nullptr, log);
            throw std::runtime_error("Fragment shader compile error: " + std::string(log));
        }
        std::cout << "Fragment shader compiled OK" << std::endl;

        // Link
        m_shaderProgram = glCreateProgram();
        glAttachShader(m_shaderProgram, vertexShader);
        glAttachShader(m_shaderProgram, fragmentShader);
        glLinkProgram(m_shaderProgram);

        glGetProgramiv(m_shaderProgram, GL_LINK_STATUS, &success);
        if (!success) {
            char log[512];
            glGetProgramInfoLog(m_shaderProgram, 512, nullptr, log);
            throw std::runtime_error("Program link error: " + std::string(log));
        }
        std::cout << "Program linked OK" << std::endl;

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
    }

    void OpenGLRenderer::createTriangle() {
        float vertices[] = {
            -0.5f, -0.5f, -3.0f,  1.0f, 0.0f, 0.0f,
             0.5f, -0.5f, -3.0f,  0.0f, 1.0f, 0.0f,
             0.0f,  0.5f, -3.0f,  0.0f, 0.0f, 1.0f
        };

        glGenVertexArrays(1, &m_vao);
        glBindVertexArray(m_vao);

        glGenBuffers(1, &m_vbo);
        glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);

        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);

        glBindVertexArray(0);
    }

    void OpenGLRenderer::beginFrame() {
    }

    void OpenGLRenderer::endFrame() {
        m_window->swapBuffers();
    }

    void OpenGLRenderer::clear(float r, float g, float b, float a) {
        glClearColor(r, g, b, a);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(m_shaderProgram);

        GLint modelLoc = glGetUniformLocation(m_shaderProgram, "model");
        GLint viewLoc = glGetUniformLocation(m_shaderProgram, "view");
        GLint projLoc = glGetUniformLocation(m_shaderProgram, "projection");

        glm::mat4 model = glm::mat4(1.0f);
        glm::mat4 view = m_camera->getViewMatrix();
        glm::mat4 projection = m_camera->getProjectionMatrix();

        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));

        glBindVertexArray(m_vao);
        glDrawArrays(GL_TRIANGLES, 0, 3);
        glBindVertexArray(0);
    }

    std::unique_ptr<IRenderer> IRenderer::create(RenderAPI api) {
        switch (api) {
        case RenderAPI::OpenGL:
            return std::make_unique<OpenGLRenderer>();
        case RenderAPI::Vulkan:
            throw std::runtime_error("Vulkan not implemented");
        default:
            throw std::runtime_error("Unknown API");
        }
    }

} // namespace MyEngine