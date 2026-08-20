cmake_minimum_required(VERSION 3.10.0)
project(my_opengl_project VERSION 0.1.0 LANGUAGES C CXX)

find_package(glfw3 3.3 REQUIRED) # Find GLFW
find_package(OpenGL REQUIRED)    # Find OpenGL

set(CMAKE_CXX_STANDARD 11)       # Use C++11
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_executable(my_opengl_project main.cpp)
target_link_libraries(my_opengl_project glfw OpenGL::GL) # Link GLFW and OpenGL

target_compile_definitions(my_opengl_project PRIVATE GL_SILENCE_DEPRECATION)