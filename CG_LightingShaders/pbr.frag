#version 330 core
in vec3 vWorldPos;
in vec3 vNormal;
out vec4 FragColor;

struct DirLight   { vec3 direction; vec3 color; };
struct PointLight { vec3 position;  vec3 color; };

uniform DirLight uDirLight;
uniform PointLight uPointLight;
uniform vec3 uViewPos;
uniform vec3 uAlbedo;
uniform float uRoughness;
uniform float uMetallic;

const float PI = 3.14159265;

float attenuation(float d)
{
    return 1.0 / (1.0 + 0.09 * d + 0.032 * d * d);
}

// D: колко микро-огледалца гледат точно по посоката H
float distributionGGX(vec3 N, vec3 H, float roughness)
{
    float a = roughness * roughness;
    float a2 = a * a;
    float NdotH = max(dot(N, H), 0.0);
    float d = NdotH * NdotH * (a2 - 1.0) + 1.0;
    return a2 / (PI * d * d);
}

// G: колко от микро-огледалцата не са засенчени от съседите си
float geometrySchlickGGX(float NdotX, float roughness)
{
    float k = (roughness + 1.0) * (roughness + 1.0) / 8.0;
    return NdotX / (NdotX * (1.0 - k) + k);
}

float geometrySmith(vec3 N, vec3 V, vec3 L, float roughness)
{
    return geometrySchlickGGX(max(dot(N, V), 0.0), roughness)
         * geometrySchlickGGX(max(dot(N, L), 0.0), roughness);
}

// F: колко светлина се отразява според ъгъла (ефект на Френел)
vec3 fresnelSchlick(float cosTheta, vec3 F0)
{
    return F0 + (1.0 - F0) * pow(1.0 - cosTheta, 5.0);
}

vec3 shade(vec3 N, vec3 V, vec3 L, vec3 lightColor)
{
    vec3 H = normalize(V + L);
    vec3 F0 = mix(vec3(0.04), uAlbedo, uMetallic);

    float D = distributionGGX(N, H, uRoughness);
    float G = geometrySmith(N, V, L, uRoughness);
    vec3  F = fresnelSchlick(max(dot(H, V), 0.0), F0);

    float NdotL = max(dot(N, L), 0.0);
    float NdotV = max(dot(N, V), 0.0);
    vec3 specular = D * G * F / (4.0 * NdotV * NdotL + 0.0001);

    vec3 kD = (vec3(1.0) - F) * (1.0 - uMetallic);
    return (kD * uAlbedo / PI + specular) * lightColor * PI * NdotL;
}

void main()
{
    vec3 N = normalize(vNormal);
    vec3 V = normalize(uViewPos - vWorldPos);

    vec3 color = shade(N, V, normalize(-uDirLight.direction), uDirLight.color);

    vec3 toLamp = uPointLight.position - vWorldPos;
    float d = length(toLamp);
    color += shade(N, V, toLamp / d, uPointLight.color) * attenuation(d);

    color += 0.03 * uAlbedo;

    color = color / (color + vec3(1.0));
    color = pow(color, vec3(1.0 / 2.2));
    FragColor = vec4(color, 1.0);
}