#создание статической библеоеки engine из источников
add_library(Engine STATIC
   Core/Window.cpp
   Renderer/OpenGL/OpenGLRenderer.cpp
 "Renderer/Camera.h")

#делаем папку движка эндж доступной для инклауда из других файлов
target_include_directories(Engine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

#поиск и подключение SDL3
find_package(SDL3 CONFIG REQUIRED)
target_link_libraries(Engine PUBLIC SDL3::SDL3)

#поиск и подключение GLEW
find_package(GLEW REQUIRED)
target_link_libraries(Engine PUBLIC GLEW::GLEW)

#поиск и подключение OpenGL
find_package(OpenGL REQUIRED)
target_link_libraries(Engine PUBLIC OpenGL::GL)