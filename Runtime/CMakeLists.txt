# Создаём исполняемый файл Runtime из main.cpp
add_executable(Runtime main.cpp)

# Линкуем его с нашей библиотекой Engine
target_link_libraries(Runtime PRIVATE Engine)

# Копируем шейдеры в папку сборки (чтобы программа их нашла)
file(COPY ${CMAKE_SOURCE_DIR}/Shaders DESTINATION ${CMAKE_BINARY_DIR})