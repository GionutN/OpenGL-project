#version 330 core

out vec4 FragColor;

in vec2 TexCoord;
in vec3 norm;
in vec3 FragCoord;

void main() 
{
	float f = 100.0, n = 0.1;
	// gl_FragCoord.z is in [0, 1];
	// first transform it in NDC
	// then negate the argument of the depth formula
	// to make it like the one used in the projection matrix

	float depth = gl_FragCoord.z * 2.0 - 1.0;
	float z = -2.0 * f * n / (depth * (f - n) - f - n) / f;
	FragColor = vec4(vec3(z), 1.0);
}