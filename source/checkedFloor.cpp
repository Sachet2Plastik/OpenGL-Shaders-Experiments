#include "checkedFloor.h"

#include "cow.h"

CheckedFloor::CheckedFloor(unsigned int size, unsigned int tileSize)
{
    m_sizeX = size;
    m_sizeY = size;
    m_tileSize = tileSize;
    setup();
}

CheckedFloor::CheckedFloor(unsigned int sizeX, unsigned int sizeY, unsigned int tileSize)
{
    m_sizeX = sizeX;
    m_sizeY = sizeY;
    m_tileSize = tileSize;
    setup();
}

void CheckedFloor::generateFace(int posX, int posY, glm::vec3 color)
{
    std::vector<glm::vec3> facedir{ {0,m_tileSize,m_tileSize}, {m_tileSize,m_tileSize,m_tileSize}, {m_tileSize,m_tileSize,0}, {0,m_tileSize,0} };
    for (int p = 0; p < 4; p++)
    {
        ModelVertexFloor mv{};
        mv.position = glm::vec3{posX, 0, posY} + facedir[p];
        mv.color = color;
        vertices.push_back(mv);
    }
    indices.push_back(m_indiceOffset + 0);
    indices.push_back(m_indiceOffset + 1);
    indices.push_back(m_indiceOffset + 2);
    indices.push_back(m_indiceOffset + 2);
    indices.push_back(m_indiceOffset + 3);
    indices.push_back(m_indiceOffset + 0);

    m_indiceOffset += 4;
}

void CheckedFloor::setup()
{
    float halfX = m_sizeX / 2.f;
    float halfY = m_sizeY / 2.f;
    for (int i = 0; i < m_sizeX; i++)
    {
        for (int j = 0; j < m_sizeY; j++)
        {
            bool white = (i + j) % 2 == 0;
            generateFace(
                (i - halfX) * m_tileSize,
                (j - halfY) * m_tileSize,
                white ? white_color : black_color
            );
        }
    }
    glCreateVertexArrays(1, &vaoHandle);
    glCreateBuffers(1, &vbo);
    glCreateBuffers(1, &ibo);

    glNamedBufferData(vbo, sizeof(ModelVertexFloor)*vertices.size(), vertices.data(), GL_STATIC_DRAW);
    glNamedBufferData(ibo, sizeof(unsigned int)*indices.size(), indices.data(), GL_STATIC_DRAW);

    glVertexArrayVertexBuffer(vaoHandle, 0, vbo, 0, sizeof(ModelVertexFloor));
    glVertexArrayVertexBuffer(vaoHandle, 1, vbo, sizeof(glm::vec3), sizeof(ModelVertexFloor));

    glVertexArrayAttribFormat(vaoHandle, 0, 3, GL_FLOAT, GL_FALSE, 0);
    glVertexArrayAttribBinding(vaoHandle, 0, 0);
    glEnableVertexArrayAttrib(vaoHandle, 0);
    glVertexArrayAttribFormat(vaoHandle, 1, 3, GL_FLOAT, GL_FALSE, 0);
    glVertexArrayAttribBinding(vaoHandle, 1, 1);
    glEnableVertexArrayAttrib(vaoHandle, 1);

    glVertexArrayElementBuffer(vaoHandle, ibo);
}

void CheckedFloor::draw()
{
    glBindVertexArray(vaoHandle);
    int size;
    glGetBufferParameteriv(GL_ELEMENT_ARRAY_BUFFER, GL_BUFFER_SIZE, &size);
    int elementsCount = size / sizeof(GLuint);
    glDrawElements(GL_TRIANGLES, elementsCount, GL_UNSIGNED_INT, 0);
}


Plane::Plane(unsigned int size, unsigned int tileSize)
{
    m_sizeX = size;
    m_sizeY = size;
    m_tileSize = tileSize;
    setup();
}

Plane::Plane(unsigned int sizeX, unsigned int sizeY, unsigned int tileSize)
{
    m_sizeX = sizeX;
    m_sizeY = sizeY;
    m_tileSize = tileSize;
    setup();
}


void Plane::setup()
{
    float halfX = m_sizeX / 2.f;
    float halfY = m_sizeY / 2.f;
    for (int i = 0; i < m_sizeX; i++)
    {
        for (int j = 0; j < m_sizeY; j++)
        {
            generateFace(
                (i - halfX) * m_tileSize,
                (j - halfY) * m_tileSize,
                {0,1,0}
            );
        }
    }
    glCreateVertexArrays(1, &vaoHandle);
    glCreateBuffers(1, &vbo);
    glCreateBuffers(1, &ibo);

    glNamedBufferData(vbo, sizeof(ModelVertexFloor)*vertices.size(), vertices.data(), GL_STATIC_DRAW);
    glNamedBufferData(ibo, sizeof(unsigned int)*indices.size(), indices.data(), GL_STATIC_DRAW);

    glVertexArrayVertexBuffer(vaoHandle, 0, vbo, 0, sizeof(ModelVertexFloor));
    //glVertexArrayVertexBuffer(vaoHandle, 1, vbo, sizeof(glm::vec3), sizeof(ModelVertexFloor));

    glVertexArrayAttribFormat(vaoHandle, 0, 3, GL_FLOAT, GL_FALSE, offsetof(ModelVertexFloor, position));
    glVertexArrayAttribBinding(vaoHandle, 0, 0);
    glEnableVertexArrayAttrib(vaoHandle, 0);
    glVertexArrayAttribFormat(vaoHandle, 1, 3, GL_FLOAT, GL_FALSE, offsetof(ModelVertexFloor, color));
    glVertexArrayAttribBinding(vaoHandle, 1, 0);
    glEnableVertexArrayAttrib(vaoHandle, 1);

    glVertexArrayElementBuffer(vaoHandle, ibo);
}


void Plane::generateFace(int posX, int posY, glm::vec3 color)
{
    std::vector<glm::vec3> facedir{ {0,m_tileSize,m_tileSize}, {m_tileSize,m_tileSize,m_tileSize}, {m_tileSize,m_tileSize,0}, {0,m_tileSize,0} };
    for (int p = 0; p < 4; p++)
    {
        ModelVertexFloor mv{};
        mv.position = glm::vec3{posX, 0, posY} + facedir[p];
        mv.color = color;
        vertices.push_back(mv);
    }
    indices.push_back(m_indiceOffset + 0);
    indices.push_back(m_indiceOffset + 1);
    indices.push_back(m_indiceOffset + 2);
    indices.push_back(m_indiceOffset + 2);
    indices.push_back(m_indiceOffset + 3);
    indices.push_back(m_indiceOffset + 0);

    m_indiceOffset += 4;
}


void Plane::draw()
{
    glBindVertexArray(vaoHandle);
    int size;
    glGetBufferParameteriv(GL_ELEMENT_ARRAY_BUFFER, GL_BUFFER_SIZE, &size);
    int elementsCount = size / sizeof(GLuint);
    glDrawElements(GL_TRIANGLES, elementsCount, GL_UNSIGNED_INT, 0);
}