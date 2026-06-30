#include "SkyBox.h"

#include <memory>
#include <string>
#include <GL/gl3w.h>

#include "Program.h"
#include "stb_image.h"

SkyBox::SkyBox()
{
    setup();
}


void SkyBox::setup()
{
    glCreateVertexArrays(1, &vaoHandle);

    glCreateBuffers(1, &vbo);
    glCreateBuffers(1, &ibo);

    glNamedBufferData(vbo, sizeof(float) * 72 , v, GL_STATIC_DRAW);
    glNamedBufferData(ibo, sizeof(GLuint) * 36 , el, GL_STATIC_DRAW);

    glVertexArrayVertexBuffer(vaoHandle, 0, vbo, 0, sizeof(float) * 3);

    glVertexArrayAttribFormat(vaoHandle, 0, 3, GL_FLOAT, GL_FALSE, 0);
    glVertexArrayAttribBinding(vaoHandle, 0, 0);
    glEnableVertexArrayAttrib(vaoHandle, 0);


    glVertexArrayElementBuffer(vaoHandle, ibo);


    glCreateTextures(GL_TEXTURE_CUBE_MAP, 1, &texID);
    const char * suffixes[] = { "px", "nx", "py", "ny", "pz", "nz" };

    std::string filename = std::string(suffixes[0]) + std::string(".png");

    std::string imagePath = "Textures/Skybox2/" + filename;

    int width, height, channels;

    stbi_set_flip_vertically_on_load(true);
    unsigned char* data = stbi_load(imagePath.c_str(), &width, &height, &channels, 0);

    stbi_image_free(data);
    glTextureStorage2D(texID , 1, GL_RGBA8, width , height);

    glTextureParameteri(texID, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTextureParameteri(texID, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTextureParameteri(texID, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTextureParameteri(texID, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTextureParameteri(texID, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);


    stbi_set_flip_vertically_on_load(false);
    for (int i = 0; i < 6; i++)
    {
        imagePath = std::string("Textures/Skybox2/") + std::string(suffixes[i]) + std::string(".png");
        data = stbi_load(imagePath.c_str(), &width, &height, &channels, 0);

        glTextureSubImage3D(texID,
            0,
            0, 0, i,
            width, height, 1,
            GL_RGBA,
            GL_UNSIGNED_BYTE,
            data
            );

        GLenum err = glGetError();
        std::cout << "GL error = " << err << std::endl;

        GLint w = 0;
        GLint h = 0;
        glGetTextureLevelParameteriv(texID, 0, GL_TEXTURE_WIDTH, &w);
        glGetTextureLevelParameteriv(texID, 0, GL_TEXTURE_HEIGHT, &h);

        std::cout << "Texture width = " << w << " height = " << h << std::endl;

        stbi_image_free(data);
        std::cout << "generating skybox tex: " << i << "\n";
    }
}

void SkyBox::draw(std::unique_ptr<Program> &shader)
{
    glBindVertexArray(vaoHandle);
    shader->SetBool("DrawSkyBox", GL_TRUE);
    glBindTextureUnit(0,texID);
    shader->SetTexture("CubeMapTex", texID);

    int size;
    glGetNamedBufferParameteriv(ibo, GL_BUFFER_SIZE, &size);
    int elementsCount = size / sizeof(GLuint);
    glDrawElements(GL_TRIANGLES, elementsCount, GL_UNSIGNED_INT, 0);
}
