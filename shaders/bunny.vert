#version 430 core

layout (location = 0) in vec3 coord3d;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec2 uv;

out vec3 Color;

uniform mat4 mvp;

void main()
{
    gl_Position = mvp * vec4(coord3d, 1.0);
    Color = (normal + vec3(1,1,1)) / 2.0f;
}