cmake_minimum_required(VERSION 3.24)

project(OpenGL_Test)
set(CMAKE_CXX_STANDARD 23)

add_subdirectory(external/glfw)

add_library(glad STATIC external/glad/src/gl.c)
target_include_directories(glad PUBLIC external/glad/include)

add_subdirectory(external/glm)

add_subdirectory(app)

file(COPY assets/ DESTINATION ${CMAKE_BINARY_DIR}/app/assets)