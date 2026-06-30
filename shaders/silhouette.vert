#version 440

layout(location=0) in vec3 coord3d;
layout(location=1) in vec3 normals;

uniform float u_offset;
uniform vec3 u_color;
uniform mat4 mvp;

out vec3 color;

void main() {
    color = u_color;
    gl_Position = mvp * vec4(coord3d + normals * u_offset, 1.0);
}