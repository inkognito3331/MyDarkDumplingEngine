# Создаём исполняемый файл Runtime из main.cpp
add_executable(Runtime main.cpp)

# Линкуем его с нашей библиотекой Engine
target_link_libraries(Runtime PRIVATE Engine)

# Копируем шейдеры в папку сборки (чтобы программа их нашла)
file(COPY ${CMAKE_SOURCE_DIR}/Shaders DESTINATION ${CMAKE_BINARY_DIR})

add_custom_command(TARGET Runtime POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/Shaders
    ${CMAKE_CURRENT_BINARY_DIR}/Shaders
)

# Копировать шейдеры при каждой сборке
add_custom_command(TARGET Runtime POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    ${CMAKE_SOURCE_DIR}/Shaders/basic.vert
    ${CMAKE_CURRENT_BINARY_DIR}/../Shaders/basic.vert
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    ${CMAKE_SOURCE_DIR}/Shaders/basic.frag
    ${CMAKE_CURRENT_BINARY_DIR}/../Shaders/basic.frag
)