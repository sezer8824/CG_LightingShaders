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
uniform float uShininess;

float attenuation(float d)
{
    return 1.0 / (1.0 + 0.09 * d + 0.032 * d * d);
}

vec3 shade(vec3 N, vec3 V, vec3 L, vec3 lightColor)
{
    float diff = max(dot(N, L), 0.0);
    diff = ceil(diff * 3.0) / 3.0;

    vec3 H = normalize(L + V);
    float spec = pow(max(dot(N, H), 0.0), uShininess * 4.0);
    spec = step(0.5, spec);
    if (diff == 0.0)
        spec = 0.0;

    return lightColor * (uAlbedo * diff + vec3(0.5) * spec);
}

void main()
{
    vec3 N = normalize(vNormal);
    vec3 V = normalize(uViewPos - vWorldPos);

    vec3 color = shade(N, V, normalize(-uDirLight.direction), uDirLight.color);

    vec3 toLamp = uPointLight.position - vWorldPos;
    float d = length(toLamp);
    color += shade(N, V, toLamp / d, uPointLight.color) * attenuation(d);

    color += 0.15 * uAlbedo;
    FragColor = vec4(color, 1.0);
}