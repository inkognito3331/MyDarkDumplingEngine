set(CMAKE_TOOLCHAIN_FILE "C:/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE STRING "Vcpkg toolchain file")

cmake_minimum_required(VERSION 3.20)
project(MyDarkDumpligEngine VERSION 0.1.0 LANGUAGES CXX)

#установка стандарт 20ых плюсов
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#подключение подпроектов
add_subdirectory(Engine)
add_subdirectory(Runtime)