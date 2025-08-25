#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include "utils.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 720

#define FOV 60.f

void framebuffer_size_callback(GLFWwindow* window, int width, int height);

// For triangle
float vertices[] = {
    // positions    // texture coords
    0.f, 0.f, 0.f,  0.f, 1.f,
    1.f, 0.f, 0.f,  1.f, 1.f,
    1.f, 1.f, 0.f,  1.f, 0.f,
    0.f, 1.f, 0.f,  0.f, 0.f
};

glm::vec3 cubePositions[] = {
    glm::vec3( 0.0f,  0.0f,  0.0f), 
    glm::vec3( 20.f,  50.f, 0.f), 
    glm::vec3(150.f, 220.f, 0.f),  
    glm::vec3(380.f, 200.f, 0.f),  
    glm::vec3( 240.f, 40.f, 0.f),  
    glm::vec3(1100.f,  30.f, -900.f),  
    glm::vec3( 1150.f, 50.f, -200.f),  
    glm::vec3( 1000.f,  200.f, 0.f), 
    glm::vec3( 150.f,  200.f, 0.f), 
    glm::vec3(130.f,  160.f, 0.f)  
};

unsigned int indices[] = {
    0, 1, 3, // first tri
    1, 2, 3 // second tri
};


int main() {
    // Init GLFW window
    glfwInit();

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "OpenGL Test", nullptr, nullptr);
    if (window == nullptr) {
        std::cerr << "Failed to create window!" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    // Init GLAD
    if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress)) {
        std::cerr << "Failed to init GLAD!" << std::endl;
        return -2;
    }

    glEnable(GL_DEPTH_TEST);

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // Creating VAO
    unsigned int VAO;
    glGenVertexArrays(1, &VAO);

    glBindVertexArray(VAO);

    // Creating VBO
    unsigned int VBO;
    glGenBuffers(1, &VBO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Creating EBO
    unsigned int EBO;
    glGenBuffers(1, &EBO);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
    
    // Set vertex attributes pointers
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // Set Texture vertex attributes
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    // -----------------------------

    // Unbind
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    // ------

    // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    Shader defaultShader("assets/shaders/default.vert", "assets/shaders/default.frag");

    // Texture
    Texture texture("assets/textures/container.jpg");

    // Get transform matrix location from shader
    unsigned int modelLoc = glGetUniformLocation(defaultShader.getId(), "model");
    // unsigned int viewLoc = glGetUniformLocation(defaultShader.getId(), "view");
    unsigned int projectionLoc = glGetUniformLocation(defaultShader.getId(), "projection");

    unsigned int originLoc = glGetUniformLocation(defaultShader.getId(), "origin");
    unsigned int sourceMinUVLoc = glGetUniformLocation(defaultShader.getId(), "sourceMinUV");
    unsigned int sourceMaxUVLoc = glGetUniformLocation(defaultShader.getId(), "sourceMaxUV");
    unsigned int sourceSizeLoc = glGetUniformLocation(defaultShader.getId(), "sourceSize");
    
    while (!glfwWindowShouldClose(window)) {
        // Input
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            glfwSetWindowShouldClose(window, true);
        }
        
        // <------ Rendering ------>

        glClearColor(.2f, .3f, .3f, 1.f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        int screenWidth, screenHeight;
        glfwGetWindowSize(window, &screenWidth, &screenHeight);

        
        // Draw Texture
        // glBindTexture(GL_TEXTURE_2D, texture.getId());
        defaultShader.use();
        // Some GLM stuff
        glm::mat4 projection;
        projection = glm::ortho(0.f, (float)screenWidth, (float)screenHeight, 0.f, 1000.f, -1000.f);
        projection = glm::scale(projection, glm::vec3{ 1.f, 1.f, 1.f });
        glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));

        glBindVertexArray(VAO);
        for (int i = 0; i < 10; i++) {
            glm::vec2 sourceSize = glm::vec2{ 100, 100 };

            float u0 = 0 / (float)texture.getWidth();
            float v0 = 1.f - sourceSize.y / (float)texture.getHeight();
            float u1 = sourceSize.x / (float)texture.getWidth();
            float v1 = 1.f - 0 / (float)texture.getHeight();
            glm::vec2 uv0 = glm::vec2{ u0, v0 };
            glm::vec2 uv1 = glm::vec2{ u1, v1 };

            glm::vec2 origin = glm::vec2{ 0.f, 0.f };

            float scale = 1.f;

            glm::mat4 model(1.f);
            model = glm::translate(model, cubePositions[i]);
            model = glm::scale(model, glm::vec3{ scale, scale, 1.f });
            // model = glm::rotate(model, (float)glfwGetTime(), glm::vec3{ 1.0f, 0.3f, 0.5f });

            glUniform2fv(sourceMinUVLoc, 1, glm::value_ptr(uv0));
            glUniform2fv(sourceMaxUVLoc, 1, glm::value_ptr(uv1));
            glUniform2fv(sourceSizeLoc, 1, glm::value_ptr(sourceSize));
            glUniform2fv(originLoc, 1, glm::value_ptr(origin));
            glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
            // glDrawArrays(GL_TRIANGLES, 0, 6);
        }

        // <----------------------->
        
        // Call events and swap buffers
        glfwPollEvents();
        glfwSwapBuffers(window);
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    defaultShader.clean();
    texture.clean();

    glfwTerminate();
    return 0;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
} 
