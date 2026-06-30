#version 440

uniform vec2 resolution;

in vec3 color;

out vec4 FragColor;

void main() {
    if (gl_FragCoord.x < resolution.x *0.5) {
        FragColor = vec4(color, 1.0);
    } else {
        FragColor = vec4(color, 0.0);
    }
}