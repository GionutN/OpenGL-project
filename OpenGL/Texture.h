#pragma once

#include <glew.h>

#include <string>
#include <iostream>

class Texture
{
public:
	Texture() = default;
	Texture(const std::string& path);
	~Texture();

	void Bind();

private:
	GLuint m_ID;

};