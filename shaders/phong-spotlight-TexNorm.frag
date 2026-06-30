#version 430 core

in vec3 position;
in vec3 normal;
in vec2 texCoord;
in vec3 tang;
in vec3 bittang;

struct Spot
{
   vec4 position;
   vec3 direction;
   vec3 intensity;
   float exponent;
   float cutoff;
   float innercutoff;
};

uniform Spot spot;

const float constantAttenuation = 1.0;
const float linearAttenuation = 0.01f;
const float quadraticAttenuation = 0.0001f;

uniform vec3 Kd;
uniform vec3 Ka;
uniform vec3 Ks;
uniform float shininess;

uniform vec3 viewPos;

uniform sampler2D Tex1;
uniform sampler2D normalMapTex;

out vec4 FragColor;

void main()
{
   vec3 Nor = normalize(normal);

   vec3 T = tang;
   vec3 B = bittang;

   mat3 tangentMat = mat3(T,B,Nor);

   vec3 N = texture(normalMapTex, texCoord).xyz;
   N = normalize(N * 2.0 - 1.0);
   N = tangentMat*N;


   vec3 L = normalize(spot.position.xyz - position);
   vec3 V = normalize(viewPos - position);
   vec3 H = normalize(V + L);

   float D = distance(spot.position.xyz, position);
   float Attenuation = 1 / (constantAttenuation + (linearAttenuation * D) + (quadraticAttenuation * pow(D, 2)));

   float theta = dot(spot.direction, -L);
   float angle = acos(theta);

   float spotAttenuation;
   if (angle < spot.innercutoff)
   {
      spotAttenuation = 1.0;
   } else {
      float spotValue = smoothstep(cos(spot.cutoff), cos(spot.innercutoff), cos(angle));
      spotAttenuation = pow(spotValue, spot.exponent);
   }
   Attenuation *= spotAttenuation;

   vec3 diffuse = max(dot(N,L),0.0) * spot.intensity * Kd * Attenuation;
   vec3 ambient = Ka * spot.intensity * Attenuation;
   vec3 specular = pow(max(dot(H,N),0.0), shininess) * spot.intensity * Ks * Attenuation;
   vec3 ambiantDiffuse = diffuse + ambient;
   //FragColor = vec4(ambiantDiffuse, 1.0);

   vec4 texColor = texture(Tex1, texCoord);

   FragColor = (vec4(ambiantDiffuse, 1.0) * texColor) + vec4(specular, 1.0);
   //FragColor = vec4(texCoord, 0.0, 1.0);
   //FragColor = texture(Tex1, vec2(0.5, 0.5));
}