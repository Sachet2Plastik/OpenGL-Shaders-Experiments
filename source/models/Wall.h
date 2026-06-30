#ifndef LAB2_CUBE_INIT_WALL_H
#define LAB2_CUBE_INIT_WALL_H

#include "Program.h"
#include "GL/gl3w.h"
#include <glm/glm.hpp>
struct ModelVertexWall {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 uv;
};

class Wall
{
public:
    Wall();
    void setup();
    void draw(const std::unique_ptr<Program> &shader);
    GLuint vaoHandle;
    GLuint vbo, vboTang, vboBitTang, ibo;
    GLuint rawTex;
    GLuint normalMap;

    std::vector<glm::vec3> tangents;
    std::vector<glm::vec3> bitTangents;
};



#endif //LAB2_CUBE_INIT_WALL_H