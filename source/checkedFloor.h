#ifndef LAB2_CUBE_INIT_CHECKEDFLOOR_H
#define LAB2_CUBE_INIT_CHECKEDFLOOR_H

#include "GL/gl3w.h"
#include <glm/mat4x4.hpp>
#include <vector>
#include <glm/glm.hpp>

struct ModelVertexFloor {
    glm::vec3 position;
    glm::vec3 color;
};

constexpr glm::vec3 white_color{1.0f, 1.0f, 1.0f};
constexpr glm::vec3 black_color{0.0f, 0.0f, 0.0f};

class CheckedFloor
{
public:
    CheckedFloor(unsigned int size, unsigned int tileSize);
    CheckedFloor(unsigned int sizeX, unsigned int sizeY, unsigned int tileSize);

    ~CheckedFloor() = default;

    void generateFace(int posX, int posY, glm::vec3 color);

    void setup();
    void draw();
private:
    GLuint vaoHandle;
    GLuint vbo, ibo;

    unsigned int m_sizeX, m_sizeY, m_tileSize;

    std::vector<ModelVertexFloor> vertices;
    std::vector<unsigned int> indices;

    unsigned int m_indiceOffset = 0;
};

class Plane
{
public:
    Plane(unsigned int size, unsigned int tileSize);
    Plane(unsigned int sizeX, unsigned int sizeY, unsigned int tileSize);
    void setup();
    void generateFace(int posX, int posY, glm::vec3 color);
    void draw();
private:
    GLuint vaoHandle;
    GLuint vbo, ibo;

    unsigned int m_sizeX, m_sizeY, m_tileSize;

    std::vector<ModelVertexFloor> vertices;
    std::vector<unsigned int> indices;

    unsigned int m_indiceOffset = 0;
};

#endif //LAB2_CUBE_INIT_CHECKEDFLOOR_H