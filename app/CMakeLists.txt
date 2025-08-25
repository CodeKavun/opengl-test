add_executable(App main.cpp utils.hpp utils.cpp)
target_link_libraries(App PRIVATE opengl32 glfw glad glm::glm)