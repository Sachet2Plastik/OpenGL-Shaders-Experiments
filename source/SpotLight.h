#ifndef LAB2_CUBE_INIT_SPOTLIGHT_H
#define LAB2_CUBE_INIT_SPOTLIGHT_H
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/gtc/matrix_transform.hpp>

struct Spot
{
    glm::vec4 position{0,20,1,1};
    glm::vec3 intensity{1,1,1};
    glm::vec3 direction = glm::normalize(glm::vec3(0,-1,0));
    float exponent = 10.0f;
    float cutoff = glm::radians(45.0f);
    float innerCutoff = glm::radians(45.0f * 0.7f);
};


#endif //LAB2_CUBE_INIT_SPOTLIGHT_H