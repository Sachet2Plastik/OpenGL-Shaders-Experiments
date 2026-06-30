#version 440

out vec4 FragColors;
in vec3 LightIntensity;

void main()
{
   FragColors = vec4(LightIntensity, 1.0);
}