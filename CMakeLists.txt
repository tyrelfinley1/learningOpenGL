cmake_minimum_required(VERSION 3.16)
project(OpenGLProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(GLEW REQUIRED)

add_executable(app src/main.cpp)
target_include_directories(app PRIVATE include)

target_link_libraries(app PRIVATE OpenGL::GL glfw GLEW::GLEW)
