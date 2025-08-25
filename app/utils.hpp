#include <string>
#include <fstream>
#include <sstream>

class Shader
{
private:
    unsigned int id;
public:
    Shader(const char* vertexPath, const char* fragmentPath);

    inline unsigned int& getId() { return id; }

    void use();
    void clean();
};

class Texture
{
private:
    unsigned int id;
    int width;
    int height;
    int nrChannels;
public:
    Texture(const char* path);

    inline unsigned int& getId() { return id; }

    inline unsigned int getWidth() const { return width; }
    inline unsigned int getHeight() const { return height; }

    void clean();
};

class Camera
{
private:
    /* data */
public:
    Camera(/* args */) {}
};