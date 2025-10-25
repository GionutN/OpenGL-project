#version 330 core

in vec2 TexCoord;
in vec3 norm;
in vec3 FragCoord;

out vec4 FragColor;

uniform vec2 viewport;
uniform sampler2D window;

void main()
{
	vec2 tex = gl_FragCoord.xy / viewport;
	FragColor = texture(window, tex);
}