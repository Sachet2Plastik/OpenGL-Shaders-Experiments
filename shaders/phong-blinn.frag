#version 440

in vec3 position;
in vec3 normal;
in vec2 texCoords;

uniform vec3 lightPos;
uniform vec3 lightIntensity;
uniform vec3 Kd;
uniform vec3 Ka;
uniform vec3 Ks;
uniform float shininess;

uniform vec3 viewPos;

uniform sampler2D Tex1;

out vec4 FragColor;

void main()
{
   vec3 N = normalize(normal);
   vec3 L = normalize(lightPos - position);
   vec3 V = normalize(viewPos - position);
   vec3 H = normalize(V + L);


   vec3 diffuse = max(dot(N,L),0.0) * lightIntensity * Kd;
   vec3 ambient = Ka * lightIntensity;
   vec3 specular = pow(max(dot(H,N),0.0), shininess) * lightIntensity * Ks;
   vec3 ambiantDiffuse = diffuse + ambient;

   vec4 texColor = texture(Tex1, TexCoords);

   FragColor = (vec4(ambiantDiffuse, 1.0) * texColor) + vec4(specular, 1.0);
}