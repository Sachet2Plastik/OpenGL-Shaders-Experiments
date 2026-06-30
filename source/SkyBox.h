#ifndef LAB2_CUBE_INIT_SKYBOX_H
#define LAB2_CUBE_INIT_SKYBOX_H
#include <memory>
#include <GL/glcorearb.h>

#include "Program.h"


class SkyBox
{
public:
    SkyBox();
    void draw(std::unique_ptr<Program> &shader);
    void setup();
private:
    unsigned int vaoHandle;
    unsigned int ibo;
    unsigned int vbo;
    GLuint texID;
};

inline float SIDE = 50.0f;
inline float SIDE_HALF = SIDE / 2.0f;
inline float v[24*3] = {
    //FRONT
    -SIDE_HALF, -SIDE_HALF, SIDE_HALF,
    SIDE_HALF, -SIDE_HALF, SIDE_HALF,
    SIDE_HALF, SIDE_HALF, SIDE_HALF,
    -SIDE_HALF, SIDE_HALF, SIDE_HALF,
    // right
    SIDE_HALF, -SIDE_HALF, SIDE_HALF,
    SIDE_HALF, -SIDE_HALF, -SIDE_HALF,
    SIDE_HALF, SIDE_HALF, -SIDE_HALF,
    SIDE_HALF, SIDE_HALF, SIDE_HALF,
    // back
    -SIDE_HALF, -SIDE_HALF, -SIDE_HALF,
    -SIDE_HALF, SIDE_HALF, -SIDE_HALF,
    SIDE_HALF, SIDE_HALF, -SIDE_HALF,
    SIDE_HALF, -SIDE_HALF, -SIDE_HALF,
    // left
    -SIDE_HALF, -SIDE_HALF, SIDE_HALF,
    -SIDE_HALF, SIDE_HALF, SIDE_HALF,
    -SIDE_HALF, SIDE_HALF, -SIDE_HALF,
    -SIDE_HALF, -SIDE_HALF, -SIDE_HALF,
    //bot
    -SIDE_HALF, -SIDE_HALF, SIDE_HALF,
    -SIDE_HALF, -SIDE_HALF, -SIDE_HALF,
    SIDE_HALF, -SIDE_HALF, -SIDE_HALF,
    SIDE_HALF, -SIDE_HALF, SIDE_HALF,
    //top
    -SIDE_HALF, SIDE_HALF, SIDE_HALF,
    SIDE_HALF, SIDE_HALF, SIDE_HALF,
    SIDE_HALF, SIDE_HALF, -SIDE_HALF,
    -SIDE_HALF, SIDE_HALF, -SIDE_HALF,
};

inline GLuint el[] = {
    0,2,1,    0,3,2,    4,6,5,     4,7,6,
    8,10,9,   8,11,10,  12,14,13,  12,15,14,
    16,18,17, 16,19,18, 20,22,21,  20,23,22
};

#endif //LAB2_CUBE_INIT_SKYBOX_H