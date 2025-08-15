#include <string>
#include <fstream>
#include <sstream>

class Shader
{
private:
    unsigned int id;
public:
    Shader(const char* vertexPath, const char* fragmentPath);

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

    void clean();
};