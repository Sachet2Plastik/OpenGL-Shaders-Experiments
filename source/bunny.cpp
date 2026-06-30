#include "bunny.h"


MeshBunny::MeshBunny()
{
    setup();
}

void MeshBunny::setup()
{
    glCreateVertexArrays(1, &vaoHandle);
    glCreateBuffers(1, &vbo);
    glCreateBuffers(1, &ibo);

    glCreateTextures(GL_TEXTURE_2D, 1, &name);

    glTextureParameteri(name, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTextureParameteri(name, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTextureParameteri(name, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTextureParameteri(name, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int width, height, channels;
/*
    stbi_set_flip_vertically_on_load(true);
    unsigned char* image =
        stbi_load("Textures/bunny.png", &width, &height, &channels, 4);

    std::cout << width << " " << height << " " << channels << std::endl;
    if (!image)
    {
        std::cout << "failed texture load\n";
        return;
    }

    glTextureStorage2D(name, 1, GL_RGBA8, width, height);

    glTextureSubImage2D(
        name,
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
    glGetTextureLevelParameteriv(name, 0, GL_TEXTURE_WIDTH, &w);

    std::cout << "Texture width = " << w << std::endl;
    stbi_image_free(image);*/


    glNamedBufferData(vbo, sizeof(ModelVertex)*3161, modelVertices, GL_STATIC_DRAW);
    glNamedBufferData(ibo, sizeof(unsigned int)*17088, modelIndices, GL_STATIC_DRAW);

    glVertexArrayVertexBuffer(vaoHandle, 0, vbo, 0, sizeof(ModelVertex));

    glVertexArrayAttribFormat(vaoHandle, 0, 3, GL_FLOAT, GL_FALSE, offsetof(ModelVertex, position));
    glVertexArrayAttribFormat(vaoHandle, 1, 3, GL_FLOAT, GL_FALSE, offsetof(ModelVertex, normal));
    //glVertexArrayAttribFormat(vaoHandle, 2, 2, GL_FLOAT, GL_FALSE, offsetof(ModelVertex, uv));

    glVertexArrayAttribBinding(vaoHandle, 0, 0);
    glVertexArrayAttribBinding(vaoHandle, 1, 0);
    //glVertexArrayAttribBinding(vaoHandle, 2, 0);

    glEnableVertexArrayAttrib(vaoHandle, 0);
    glEnableVertexArrayAttrib(vaoHandle, 1);
    //glEnableVertexArrayAttrib(vaoHandle, 2);

    glVertexArrayElementBuffer(vaoHandle, ibo);
}

void MeshBunny::draw(const std::unique_ptr<Program>& shader)
{
    glBindVertexArray(vaoHandle);
    //shader->SetTexture("Tex1", name);

    int size;
    glGetNamedBufferParameteriv(ibo, GL_BUFFER_SIZE, &size);
    int elementsCount = size / sizeof(GLuint);
    glDrawElements(GL_TRIANGLES, elementsCount, GL_UNSIGNED_INT, 0);
}
