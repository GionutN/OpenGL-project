#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <vector>

#include "Core.h"
#include "Texture.h"
#include "Shader.h"

class Mesh
{
protected:
	struct Vertex
	{
		glm::vec3 Position;
		glm::vec3 Normal;
		glm::vec2 TexCoords;
	};

public:
	Mesh() = default;
	Mesh(const std::vector<Vertex>& vertices, const std::vector<GLuint>& indices, const std::vector<Ref<Texture>>& texs);
	Mesh(const std::vector<Vertex>& vertices, const std::vector<GLuint>& indices, const glm::vec3& color);
	virtual ~Mesh();

	void Draw(Ref<Shader>& shader, const glm::mat4& transform);

	void SetPosition(const glm::vec3& pos) { m_Position = pos; }
	glm::vec3 GetPosition() { return m_Position; }
	glm::vec3 GetColor() { return m_Color; }

protected:
	void SetupMesh();

protected:
	std::vector<Vertex> m_Vertices;
	std::vector<GLuint> m_Indices;
	std::vector<Ref<Texture>> m_Textures;

	glm::vec3 m_Color = { 1.0f, 1.0f, 1.0f };
	glm::vec3 m_Position = { 0.0f, 0.0f, 0.0f };

private:
	GLuint m_VAO, m_VBO, m_EBO;

};

class Quad : public Mesh
{
public:
	Quad(const std::vector<Ref<Texture>>& texs);
	Quad(const glm::vec3& color);

};

class Cube : public Mesh
{
public:
	Cube(const std::vector<Ref<Texture>>& texs);
	Cube(const glm::vec3& color);

};

class Sphere : public Mesh
{
public:
	Sphere(const glm::vec3& color, int vdivs, int hdivs);
	Sphere(const std::vector<Ref<Texture>>& texs, int vdivs, int hdivs);

};