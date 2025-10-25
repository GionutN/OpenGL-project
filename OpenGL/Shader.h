#pragma once

#include <glew.h>
#include <glm/glm.hpp>

#include <string>
#include <vector>

#include "Texture.h"
#include "Core.h"

class Shader
{
public:
	Shader() = default;
	Shader(const std::string& vertexPath, const std::string& fragmentPath);
	~Shader() { glDeleteProgram(m_ID); }

	void Use();

	void SetUniform1f(const std::string& name, float val);
	void SetUniform1i(const std::string& name, int val);
	void SetUniform2f(const std::string& name, const glm::vec2& val);
	void SetUniform3f(const std::string& name, const glm::vec3& val);
	void SetUniform3i(const std::string& name, int x, int y, int z);
	void SetUniformMatrix4f(const std::string& name, const glm::mat4& mat);

private:
	static constexpr unsigned int s_MaxTextures = 8;

private:
	GLuint m_ID = 0;

	std::vector<Ref<Texture>> m_Textures;

};