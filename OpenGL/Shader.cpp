#include "Shader.h"

#include <fstream>
#include <sstream>
#include <iostream>

Shader::Shader(const std::string& vertexPath, const std::string& fragmentPath)
{
	std::stringstream vss, fss;
	std::string vSource, fSource;
	std::ifstream vFile, fFile;
	vFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	fFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	
	try {
		vFile.open(vertexPath);
		fFile.open(fragmentPath);

		vss << vFile.rdbuf();
		fss << fFile.rdbuf();

		vSource = vss.str();
		fSource = fss.str();

		vFile.close();
		fFile.close();
	}
	catch (std::ifstream::failure err) {
		std::cout << "Shader File Opening Error " << err.what() << std::endl;
	}

	GLint success;
	char info[512];
	const char* vShaderCode = vSource.c_str();
	const char* fShaderCode = fSource.c_str();

	GLuint vShader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vShader, 1, &vShaderCode, nullptr);
	glCompileShader(vShader);
	glGetShaderiv(vShader, GL_COMPILE_STATUS, &success);
	if (!success) {
		glGetShaderInfoLog(vShader, 512, nullptr, info);
		std::cout << "Vertex Shader Compilation Error\n" << info << std::endl;
	}

	GLuint fShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fShader, 1, &fShaderCode, nullptr);
	glCompileShader(fShader);
	glGetShaderiv(fShader, GL_COMPILE_STATUS, &success);
	if (!success) {
		glGetShaderInfoLog(fShader, 512, nullptr, info);
		std::cout << "Fragment Shader Compilation Error\n" << info << std::endl;
	}

	m_ID = glCreateProgram();
	glAttachShader(m_ID, vShader);
	glAttachShader(m_ID, fShader);
	glLinkProgram(m_ID);
	glGetProgramiv(m_ID, GL_LINK_STATUS, &success);
	if (!success) {
		glGetProgramInfoLog(fShader, 512, nullptr, info);
		std::cout << "Shader Program Linking Error\n" << info << std::endl;
	}

	glDeleteShader(vShader);
	glDeleteShader(fShader);
}

void Shader::Use()
{
	//bind the shader
	glUseProgram(m_ID);
}

void Shader::SetUniform1f(const std::string& name, float val)
{
	Use();
	glUniform1f(glGetUniformLocation(m_ID, name.c_str()), val);
}

void Shader::SetUniform1i(const std::string& name, int val)
{
	Use();
	glUniform1i(glGetUniformLocation(m_ID, name.c_str()), val);
}

void Shader::SetUniform2f(const std::string& name, const glm::vec2& val)
{
	Use();
	glUniform2f(glGetUniformLocation(m_ID, name.c_str()), val.x, val.y);
}

void Shader::SetUniform3f(const std::string& name, const glm::vec3& val)
{
	Use();
	glUniform3f(glGetUniformLocation(m_ID, name.c_str()), val.x, val.y, val.z);
}

void Shader::SetUniform3i(const std::string& name, int x, int y, int z)
{
	Use();
	glUniform3i(glGetUniformLocation(m_ID, name.c_str()), x, y, z);
}

void Shader::SetUniformMatrix4f(const std::string& name, const glm::mat4& mat)
{
	Use();
	glUniformMatrix4fv(glGetUniformLocation(m_ID, name.c_str()), 1, GL_FALSE, &mat[0][0]);
}