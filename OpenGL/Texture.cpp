#include "Texture.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

Texture::Texture(const std::string& path)
{
	glGenTextures(1, &m_ID);
	glBindTexture(GL_TEXTURE_2D, m_ID);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	//loading the texture
	int width, height, nChannels;
	char format = path[path.size() - 2]; //n for png p for jpg
	GLuint internalFormat = (format == 'n') ? GL_RGBA : GL_RGB;
	uint8_t* data = stbi_load(path.c_str(), &width, &height, &nChannels, 0);
	if (!data) {
		std::cout << "Failed to load texture at " << path << std::endl;
	}
	glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, internalFormat,
		GL_UNSIGNED_BYTE, data);
	glGenerateMipmap(GL_TEXTURE_2D);
	stbi_image_free(data);
}

Texture::~Texture()
{
	glDeleteTextures(1, &m_ID);
}

void Texture::Bind()
{
	glBindTexture(GL_TEXTURE_2D, m_ID);
}