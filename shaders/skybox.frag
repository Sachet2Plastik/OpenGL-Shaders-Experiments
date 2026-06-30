#version 440

uniform samplerCube CubeMapTex;

uniform bool DrawSkyBox;

uniform vec4 MaterialColor;
uniform float ReflectFactor;

in vec3 ReflectDir;
in vec3 RefractDirR;
in vec3 RefractDirG;
in vec3 RefractDirB;

out vec4 FragColor;

void main() {
    if (DrawSkyBox) {
        vec4 CubeMapColor = texture(CubeMapTex, ReflectDir);
        FragColor = CubeMapColor;
    } else {
        vec4 reflectColor = texture(CubeMapTex, ReflectDir);
        vec4 refractColor;
        refractColor.r = texture(CubeMapTex, RefractDirR).r;
        refractColor.g = texture(CubeMapTex, RefractDirG).g;
        refractColor.b = texture(CubeMapTex, RefractDirB).b;

        FragColor = mix(refractColor, reflectColor, ReflectFactor);
    }
}