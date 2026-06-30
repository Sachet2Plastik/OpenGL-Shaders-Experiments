#ifndef __BUNNY
#define __BUNNY

#include "Program.h"
#include "GL/gl3w.h"
#include <glm/mat4x4.hpp>
#include <vector>
#include <glm/glm.hpp>
#include "bunny2.h"



class MeshBunny
{
public:
    MeshBunny();
    void setup();
    void draw(const std::unique_ptr<Program> &shader);
    GLuint vaoHandle;
    GLuint vbo, ibo;
    GLuint name;
};

#endif
