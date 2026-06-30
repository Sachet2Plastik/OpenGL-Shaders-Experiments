#version 440

in vec3 position;
in vec3 normal;

uniform vec3 lightPos;
uniform vec3 lightIntensity;
uniform vec3 Kd;
uniform vec3 Ka;
uniform vec3 Ks;
uniform float shininess;

uniform vec3 viewPos;

out vec4 FragColor;

void main()
{
   vec3 N = normalize(normal);
   vec3 L = normalize(lightPos - position);
   vec3 V = normalize(viewPos - position);
   vec3 R = reflect(-L, N);

   vec3 diffuse = max(dot(N,L),0.0) * lightIntensity * Kd;
   vec3 ambient = Ka * lightIntensity;
   vec3 specular = pow(max(dot(R,V),0.0), shininess) * lightIntensity * Ks;
   vec3 color = diffuse + specular + ambient;   

   FragColor = vec4(color, 1.0);
}