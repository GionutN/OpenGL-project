#version 330 core

in vec2 TexCoord;
in vec3 norm;
in vec3 FragCoord;

out vec4 FragColor;

struct Maps {
    sampler2D diffuse;
    sampler2D specular;
    sampler2D emissive;
};
uniform Maps maps;

struct Material {
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    vec3 emissive;
    float shininess;
};
uniform Material material;
uniform int usingTex;

void main()
{
	Material fmaterial;
    vec3 base = vec3(1.0);
    float alpha = 1.0;
    if (usingTex != 0) {
        vec4 diff = texture(maps.diffuse, TexCoord);
        alpha = diff.a;
        if (diff.a < 0.05) {
            discard;
        }
        fmaterial.diffuse = diff.xyz;
        vec3 emis = vec3(texture(maps.emissive, TexCoord));
        fmaterial.emissive = emis;
    }
    else {
        fmaterial.diffuse = material.diffuse;
        fmaterial.emissive = vec3(0.0);
    }

    base = fmaterial.emissive + fmaterial.diffuse;
    FragColor = vec4(base, alpha);
}