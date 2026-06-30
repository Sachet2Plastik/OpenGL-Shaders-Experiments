#version 430 core

layout(location=0) in vec3 coord3d;
layout(location=1) in vec3 normals;
layout(location=2) in vec2 vertexTexCoords;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform mat3 normalMatrix;
uniform mat4 mvp;

out vec3 position;
out vec3 normal;
out vec2 texCoords;

void main(void)
{
   
   position = vec3(model * vec4(coord3d,1.0));
   normal = normalMatrix * normals;
   texCoords = vertexTexCoords;

   gl_Position = mvp * vec4(coord3d,1.0);
}
