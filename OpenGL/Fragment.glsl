#version 330 core

#define MAX_DIRLIGHTS 3
#define MAX_POINTLIGHTS 8
#define MAX_SPOTLIGHTS 3

out vec4 FragColor;

in vec2 TexCoord;
in vec3 norm;
in vec3 FragCoord;

uniform vec2 viewport;
uniform vec3 eyePos;
uniform int usingTex;
uniform float time;
uniform ivec3 nlights;  // x for directional, y for point, z for spot lights

struct Maps {
    sampler2D diffuse;
    sampler2D specular;
    sampler2D emissive;
};
uniform Maps maps;

struct DirLight {
    vec3 color;
    vec3 direction;
};
uniform DirLight dirlight[MAX_DIRLIGHTS];

struct PointLight {
    vec3 color;
    vec3 position;

    float constant;
    float linear;
    float quadratic;
};
uniform PointLight pointlight[MAX_POINTLIGHTS];

struct SpotLight {
    vec3 color;
    vec3 position;
    vec3 direction;
    sampler2D mask;
    float icutOff;
    float ocutOff;

    float constant;
    float linear;
    float quadratic;
};
uniform SpotLight spotlight[MAX_SPOTLIGHTS];

struct Material {
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    vec3 emissive;
    float shininess;
};
uniform Material material;

vec3 DirLightContribution(DirLight light, Material mat) {
    // ambient
    float ambientStrength = 0.1;
    vec3 ambient = ambientStrength * mat.ambient * light.color;

    // diffuse
    vec3 lightDir = light.direction;  // from the light to the fragment
    lightDir = normalize(lightDir);
    float diff = max(dot(-lightDir, norm), 0.0);
    vec3 diffuse = diff * mat.diffuse * light.color;

    // specular
    float specStrength = 0.5;
    vec3 reflDir = reflect(lightDir, norm);
    vec3 eyeDir = normalize(eyePos - FragCoord);
    float spec = pow(max(dot(eyeDir, reflDir), 0.0), mat.shininess);
    vec3 specular = spec * specStrength * mat.specular * light.color;

    return (ambient + diffuse + specular);
}

vec3 PointLightContribution(PointLight light, Material mat) {
    // ambient
    float ambientStrength = 0.1;
    vec3 ambient = ambientStrength * mat.ambient * light.color;

    // diffuse
    vec3 lightDir = FragCoord - light.position;  // from the light to the fragment
    lightDir = normalize(lightDir);
    float diff = max(dot(-lightDir, norm), 0.0);
    vec3 diffuse = diff * mat.diffuse * light.color;

    // specular
    float specStrength = 0.5;
    vec3 reflDir = reflect(lightDir, norm);
    vec3 eyeDir = normalize(eyePos - FragCoord);
    float spec = pow(max(dot(eyeDir, reflDir), 0.0), mat.shininess);
    vec3 specular = spec * specStrength * mat.specular * light.color;

    float distance = length(FragCoord - light.position);
    float intensity = 1.0 / (light.constant + light.linear * distance + light.quadratic * distance * distance);

    return (intensity * (ambient + diffuse + specular));
}

vec3 SpotLightContribution(SpotLight light, Material mat) {

    float distance = length(FragCoord - light.position);
    float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * distance * distance);

    // ambient
    float ambientStrength = 0.1;
    vec3 ambient = ambientStrength * mat.ambient * light.color;

    // diffuse
    vec3 lightDir = FragCoord - light.position;  // from the light to the fragment
    lightDir = normalize(lightDir);
    vec3 spotDir = normalize(light.direction);
    float costheta = dot(lightDir, spotDir);

    float diff = max(dot(-lightDir, norm), 0.0);
    vec3 diffuse = diff * mat.diffuse * light.color;

    // specular
    float specStrength = 0.5;
    vec3 reflDir = reflect(lightDir, norm);
    vec3 eyeDir = normalize(eyePos - FragCoord);
    float spec = pow(max(dot(eyeDir, reflDir), 0.0), mat.shininess);
    vec3 specular = spec * specStrength * mat.specular * light.color;

    float epsilon = light.icutOff - light.ocutOff;
    float intensity = (costheta - light.ocutOff) / epsilon;
    intensity = clamp(intensity, 0.0, 1.0);

    // compute the mask texel
    //vec2 NDCuv = gl_FragCoord.xy / viewport;
    //vec2 crtfragdir = -normalize(NDCuv - vec2(0.5));
    //float theta = acos(costheta);
    //float gamma = acos(light.ocutOff);
    //vec3 lightmask = vec3(texture(light.mask, theta / gamma * 0.5 * crtfragdir + vec2(0.5)));

    vec3 base = (ambient + diffuse + specular);
    //base = base * lightmask;
    return (intensity * attenuation * base);
}

void main()
{
    Material fmaterial;
    float alpha = 1.0;
    if (usingTex != 0) {
        vec4 diff = texture(maps.diffuse, TexCoord);
        alpha = diff.a;
        if (diff.a < 0.05) {
            discard;
        }
        fmaterial.ambient = diff.xyz;
        fmaterial.diffuse = diff.xyz;
        vec3 specc = vec3(texture(maps.specular, TexCoord));
        fmaterial.specular = specc;
        vec3 emis = vec3(texture(maps.emissive, TexCoord));
        fmaterial.emissive = emis;
    }
    else {
        fmaterial.ambient = material.ambient;
        fmaterial.diffuse = material.diffuse;
        fmaterial.specular = material.specular;
        fmaterial.emissive = vec3(0.0);
    }
    fmaterial.shininess = material.shininess;


    
    vec3 base = vec3(0.0);
    for (int i = 0; i < nlights.x; i++)
        base += DirLightContribution(dirlight[i], fmaterial);
    for (int i = 0; i < nlights.y; i++)
        base += PointLightContribution(pointlight[i], fmaterial);
    for (int i = 0; i < nlights.z; i++)
        base += SpotLightContribution(spotlight[i], fmaterial);

    base += fmaterial.emissive;
    FragColor = vec4(base, alpha);
}