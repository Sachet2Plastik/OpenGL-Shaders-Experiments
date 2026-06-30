#version 440

layout(location=0) in vec3 vPos;
layout(location=1) in vec3 vNor;

uniform bool DrawSkyBox;

uniform mat3 NormalMatrix;
uniform mat4 ModelMat;
uniform mat4 MVP;
uniform float etaR;
uniform float etaG;
uniform float etaB;

uniform vec3 WorldCameraPos;

out vec3 ReflectDir;
out vec3 RefractDirR;
out vec3 RefractDirG;
out vec3 RefractDirB;

void main() {
    vec3 P = vec3(ModelMat * vec4(vPos, 1.0));
    vec3 N = normalize(mat3(NormalMatrix)*vNor);
    vec3 V = normalize(WorldCameraPos - P);
    if (DrawSkyBox) {
        ReflectDir = vPos;
    } else {
        ReflectDir = reflect(-V,N);
        RefractDirR = refract(-V,N,etaR);
        RefractDirG = refract(-V,N,etaG);
        RefractDirB = refract(-V,N,etaB);
    }

    gl_Position = MVP * vec4(vPos, 1.0);
}