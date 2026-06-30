#version 440

layout(location=0) in vec3 coord3d;
layout(location=1) in vec3 normal;

uniform mat4 model;  //4x4 mat
uniform mat4 view;  //4x4 mat
uniform mat4 projection;  //4x4 mat
uniform mat3 normalMatrix;

uniform vec3 lightPos; //light position in world space
uniform vec3 viewPos;  //camera position in world space

uniform vec3 Ia;
uniform vec3 Id;
uniform vec3 Is;

uniform vec3 Ka;
uniform vec3 Kd;
uniform vec3 Ks;
uniform float shininess;

out vec3 LightIntensity;
void main(void)
{
   gl_Position = (projection * (view * (model * vec4( coord3d,1.0))));
   vec3 P = vec3(model * vec4(coord3d,1.0));

   vec3 L = normalize(lightPos - P);
   vec3 N = normalize(transpose(inverse(mat3(model))) * normal);
   vec3 V = normalize(viewPos - P);
   vec3 R = reflect(-L, N);

   vec3 ambient = Ia * Ka;
   vec3 diffuse = Id * Kd * max(dot(L,N),0.0);
   vec3 specular = vec3(0.0f);
   specular = Is * Ks * pow(max(dot(R, V), 0.0), shininess);
   LightIntensity = ambient + diffuse + specular;

}
