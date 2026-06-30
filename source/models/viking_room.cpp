#include "viking_room.h"
#include "stb_image.h"


MeshVikingRoom::MeshVikingRoom()
{
    setup();
}

static void computeTangentsBasis(std::vector<glm::vec3>& tangents, std::vector<glm::vec3>& bitangents)
{
    for (int i = 0 ; i < 4725; i+=3)
    {
        glm::vec3 v0 = modelVerticesViking[i].position;
        glm::vec3 v1 = modelVerticesViking[i+1].position;
        glm::vec3 v2 = modelVerticesViking[i+2].position;

        glm::vec2 uv0 = modelVerticesViking[i].uv;
        glm::vec2 uv1 = modelVerticesViking[i+1].uv;
        glm::vec2 uv2 = modelVerticesViking[i+2].uv;

        glm::vec3 deltaPos1 = v1-v0;
        glm::vec3 deltaPos2 = v2-v0;

        glm::vec2 deltaUV1 = uv1-uv0;
        glm::vec2 deltaUV2 = uv2-uv0;

        float r = 1.0f / (deltaUV1.x * deltaUV2.y - deltaUV1.y * deltaUV2.x);

        glm::vec3 tangent = (deltaPos1*deltaUV2.y-deltaPos2*deltaUV1.y)*r;
        glm::vec3 bitangent = (deltaPos2*deltaUV1.x-deltaPos1*deltaUV2.x)*r;

        tangents.push_back(tangent);
        tangents.push_back(tangent);
        tangents.push_back(tangent);
        bitangents.push_back(bitangent);
        bitangents.push_back(bitangent);
        bitangents.push_back(bitangent);
    }
}

void MeshVikingRoom::setup()
{
    glCreateTextures(GL_TEXTURE_2D, 1, &rawTex);
    glCreateTextures(GL_TEXTURE_2D, 1, &normalMap);

    glTextureParameteri(rawTex, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTextureParameteri(rawTex, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTextureParameteri(rawTex, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTextureParameteri(rawTex, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTextureParameteri(normalMap, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTextureParameteri(normalMap, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTextureParameteri(normalMap, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTextureParameteri(normalMap, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int width, height, channels;

    stbi_set_flip_vertically_on_load(true);
    unsigned char* image =
        stbi_load("Textures/Rock2/RockColor.png", &width, &height, &channels, 4);


    std::cout << width << " " << height << " " << channels << std::endl;
    if (!image)
    {
        std::cout << "failed texture load\n";
        return;
    }

    glTextureStorage2D(rawTex, 1, GL_RGBA8, width, height);

    glTextureSubImage2D(
        rawTex,
        0,
        0,
        0,
        width,
        height,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        image
    );

    GLenum err = glGetError();
    std::cout << "GL error = " << err << std::endl;

    GLint w = 0;
    glGetTextureLevelParameteriv(rawTex, 0, GL_TEXTURE_WIDTH, &w);

    std::cout << "Texture width = " << w << std::endl;
    stbi_image_free(image);
    // normalmap
    image = stbi_load("Textures/Rock2/RockNormal.png", &width, &height, &channels, 4);
    std::cout << width << " " << height << " " << channels << std::endl;
    if (!image)
    {
        std::cout << "failed texture load\n";
        return;
    }

    glTextureStorage2D(normalMap, 1, GL_RGBA8, width, height);

    glTextureSubImage2D(
        normalMap,
        0,
        0,
        0,
        width,
        height,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        image
    );

    err = glGetError();
    std::cout << "GL error = " << err << std::endl;

    w = 0;
    glGetTextureLevelParameteriv(normalMap, 0, GL_TEXTURE_WIDTH, &w);

    std::cout << "Texture width = " << w << std::endl;
    stbi_image_free(image);

    glCreateVertexArrays(1, &vaoHandle);
    glCreateBuffers(1, &vbo);
    glCreateBuffers(1, &vboTang);
    glCreateBuffers(1, &vboBitTang);
    glCreateBuffers(1, &ibo);

    computeTangentsBasis(tangents, bitTangents);

    glNamedBufferData(vbo, sizeof(ModelVertexViking)*4725, modelVerticesViking, GL_STATIC_DRAW);
    glNamedBufferData(vboTang, sizeof(glm::vec3)*tangents.size(), tangents.data(), GL_STATIC_DRAW);
    glNamedBufferData(vboBitTang, sizeof(glm::vec3)*bitTangents.size(), bitTangents.data(), GL_STATIC_DRAW);
    glNamedBufferData(ibo, sizeof(unsigned int)*11484, modelIndicesViking, GL_STATIC_DRAW);

    glVertexArrayVertexBuffer(vaoHandle, 0, vbo, 0, sizeof(ModelVertexViking));
    glVertexArrayVertexBuffer(vaoHandle, 1, vboTang, 0, sizeof(glm::vec3));
    glVertexArrayVertexBuffer(vaoHandle, 2, vboBitTang, 0, sizeof(glm::vec3));


    glVertexArrayAttribFormat(vaoHandle, 0, 3, GL_FLOAT, GL_FALSE, offsetof(ModelVertexViking, position));
    glVertexArrayAttribFormat(vaoHandle, 1, 3, GL_FLOAT, GL_FALSE, offsetof(ModelVertexViking, normal));
    glVertexArrayAttribFormat(vaoHandle, 2, 2, GL_FLOAT, GL_FALSE, offsetof(ModelVertexViking, uv));
    glVertexArrayAttribFormat(vaoHandle, 3, 3, GL_FLOAT, GL_FALSE, 0);
    glVertexArrayAttribFormat(vaoHandle, 4, 3, GL_FLOAT, GL_FALSE, 0);



    glVertexArrayAttribBinding(vaoHandle, 0, 0);
    glVertexArrayAttribBinding(vaoHandle, 1, 0);
    glVertexArrayAttribBinding(vaoHandle, 2, 0);
    glVertexArrayAttribBinding(vaoHandle, 3, 1);
    glVertexArrayAttribBinding(vaoHandle, 4, 2);

    glEnableVertexArrayAttrib(vaoHandle, 0);
    glEnableVertexArrayAttrib(vaoHandle, 1);
    glEnableVertexArrayAttrib(vaoHandle, 2);
    glEnableVertexArrayAttrib(vaoHandle, 3);
    glEnableVertexArrayAttrib(vaoHandle, 4);

    glVertexArrayElementBuffer(vaoHandle, ibo);
}

void MeshVikingRoom::draw(const std::unique_ptr<Program>& shader)
{
    glBindVertexArray(vaoHandle);
    shader->SetTexture("Tex1", rawTex);
    shader->SetTexture("normalMapTex", normalMap);

    int size;
    glGetNamedBufferParameteriv(ibo, GL_BUFFER_SIZE, &size);
    int elementsCount = size / sizeof(GLuint);
    glDrawElements(GL_TRIANGLES, elementsCount, GL_UNSIGNED_INT, 0);
}