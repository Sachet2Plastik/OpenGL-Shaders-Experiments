#version 440

in vec3 position;
in vec3 normal;

uniform vec3 lightPos;
uniform vec3 lightIntensity;
uniform vec3 Kd;
uniform vec3 Ka;
uniform vec3 Ks;
uniform float shininess;
uniform vec2 resolution;

uniform vec3 viewPos;

out vec4 FragColor;

const int levels = 4;
const float scaleFactor = 1.0;

void main() {
    if (gl_FragCoord.x < resolution.x *0.5) {
        vec3 N = normalize(normal);
        vec3 L = normalize(lightPos - position);
        vec3 V = normalize(viewPos - position);

        vec3 ambient = Ka * lightIntensity;

        float cosine = dot(L,N);
        float value = floor(cosine * levels) * scaleFactor;

        vec3 diffuse = value * Kd;

        FragColor = vec4(diffuse + ambient, 1.0);
    } else {
        vec3 N = normalize(normal);
        vec3 L = normalize(lightPos - position);
        vec3 V = normalize(viewPos - position);
        vec3 H = normalize(V + L);


        vec3 diffuse = max(dot(N,L),0.0) * lightIntensity * Kd;
        vec3 ambient = Ka * lightIntensity;
        vec3 specular = pow(max(dot(H,N),0.0), shininess) * lightIntensity * Ks;


        FragColor = vec4(ambient + diffuse + specular, 1.0);
    }

}