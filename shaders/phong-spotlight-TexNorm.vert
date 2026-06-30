#version 430 core

layout(location=0) in vec3 coord3d;
layout(location=1) in vec3 vertexNormal;
layout(location=2) in vec2 vertexTexCoords;
layout(location=3) in vec3 vertexTangent;
layout(location=4) in vec3 vertexBitTangent;


uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform mat3 normalMatrix;
uniform mat4 mvp;

out vec3 position;
out vec3 normal;
out vec2 texCoord;
out vec3 tang;
out vec3 bittang;

void main(void)
{
   texCoord = vertexTexCoords;
   position = vec3(model * vec4(coord3d,1.0));

   mat3 worldMat = mat3(model);
   normal = normalize(worldMat * vertexNormal);
   tang = normalize(worldMat * vertexTangent);
   bittang = normalize(worldMat * vertexBitTangent);

   gl_Position = mvp * vec4(coord3d,1.0);
}
