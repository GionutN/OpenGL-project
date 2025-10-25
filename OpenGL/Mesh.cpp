#include "Mesh.h"

Mesh::Mesh(const std::vector<Vertex>& vertices, const std::vector<GLuint>& indices, const std::vector<Ref<Texture>>& texs)
{
	m_Vertices = vertices;
	m_Indices = indices;
	m_Textures = texs;

	SetupMesh();
}

Mesh::Mesh(const std::vector<Vertex>& vertices, const std::vector<GLuint>& indices, const glm::vec3& color)
{
	m_Vertices = vertices;
	m_Indices = indices;
	m_Color = color;
	m_Textures = std::vector<Ref<Texture>>(0);

	SetupMesh();
}

Mesh::~Mesh()
{
	glDeleteBuffers(1, &m_EBO);
	glDeleteBuffers(1, &m_VBO);
	glDeleteVertexArrays(1, &m_VAO);
}

void Mesh::Draw(Ref<Shader>& shader, const glm::mat4& transform)
{
	shader->Use();
	shader->SetUniformMatrix4f("model", transform);
	if (m_Textures.size() == 0) {
		shader->SetUniform1i("usingTex", 0);
		shader->SetUniform3f("material.ambient", GetColor());
		shader->SetUniform3f("material.diffuse", GetColor());
		shader->SetUniform3f("material.specular", glm::vec3(1.0f));
	} 
	else {
		shader->SetUniform1i("usingTex", 1);
		for (int i = 0; i < m_Textures.size(); i++) {
			glActiveTexture(GL_TEXTURE0 + i);
			m_Textures[i]->Bind();
		}
	}
	shader->SetUniform1f("material.shininess", 64.0f);
	glBindVertexArray(m_VAO);
	glDrawElements(GL_TRIANGLES, m_Indices.size(), GL_UNSIGNED_INT, 0);
	glBindVertexArray(0);
}

void Mesh::SetupMesh()
{
	glGenVertexArrays(1, &m_VAO);
	glGenBuffers(1, &m_VBO);
	glGenBuffers(1, &m_EBO);

	//vertex array object
	glBindVertexArray(m_VAO);

	//vertex buffer object
	glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
	glBufferData(GL_ARRAY_BUFFER, m_Vertices.size() * sizeof(Vertex), m_Vertices.data(), GL_STATIC_DRAW);

	//element buffer object
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, m_Indices.size() * sizeof(GLuint), m_Indices.data(), GL_STATIC_DRAW);

	//position
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
	glEnableVertexAttribArray(0);
	//normal
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(sizeof(glm::vec3)));
	glEnableVertexAttribArray(1);
	//texture
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(2 * sizeof(glm::vec3)));
	glEnableVertexAttribArray(2);

	glBindVertexArray(0);
}

Quad::Quad(const std::vector<Ref<Texture>>& texs) :
	Mesh()
{
	glm::vec3 m_Norm = { 0.0f, 0.0f, 1.0f };
	m_Vertices = {
		{glm::vec3(-0.5f, -0.5f, 0.0f), m_Norm, glm::vec2(0.0f, 0.0f)},
		{glm::vec3(0.5f, -0.5f, 0.0f), m_Norm, glm::vec2(1.0f, 0.0f)},
		{glm::vec3(0.5f,  0.5f, 0.0f), m_Norm, glm::vec2(1.0f, 1.0f)},
		{glm::vec3(-0.5f,  0.5f, 0.0f), m_Norm, glm::vec2(0.0f, 1.0f)}
	};
	m_Indices = {
		0, 1, 2,
		2, 3, 0
	};

	m_Textures = texs;
	SetupMesh();
}

Quad::Quad(const glm::vec3& color) :
	Mesh()
{
	glm::vec3 m_Norm = { 0.0f, 0.0f, 1.0f };
	m_Vertices = {
		//            x      y     z                        u     v 
		{glm::vec3(-0.5f, -0.5f, 0.0f), m_Norm, glm::vec2(0.0f, 0.0f)},
		{glm::vec3( 0.5f, -0.5f, 0.0f), m_Norm, glm::vec2(1.0f, 0.0f)},
		{glm::vec3( 0.5f,  0.5f, 0.0f), m_Norm, glm::vec2(1.0f, 1.0f)},
		{glm::vec3(-0.5f,  0.5f, 0.0f), m_Norm, glm::vec2(0.0f, 1.0f)}
	};
	m_Indices = {
		0, 1, 2,
		2, 3, 0
	};
	m_Textures = std::vector<Ref<Texture>>(0);
	m_Color = color;

	SetupMesh();
}

Cube::Cube(const std::vector<Ref<Texture>>& texs)
{
	m_Vertices = {
		//            x      y      z                 x      y      z                u     v
		{glm::vec3(-0.5f, -0.5f,  0.5f), glm::vec3( 0.0f,  0.0f,  1.0f), glm::vec2(0.0f, 0.0f)},
		{glm::vec3( 0.5f, -0.5f,  0.5f), glm::vec3( 0.0f,  0.0f,  1.0f), glm::vec2(1.0f, 0.0f)},
		{glm::vec3( 0.5f,  0.5f,  0.5f), glm::vec3( 0.0f,  0.0f,  1.0f), glm::vec2(1.0f, 1.0f)},
		{glm::vec3(-0.5f,  0.5f,  0.5f), glm::vec3( 0.0f,  0.0f,  1.0f), glm::vec2(0.0f, 1.0f)},

		{glm::vec3( 0.5f, -0.5f,  0.5f), glm::vec3( 1.0f,  0.0f,  0.0f), glm::vec2(0.0f, 0.0f)},
		{glm::vec3( 0.5f, -0.5f, -0.5f), glm::vec3( 1.0f,  0.0f,  0.0f), glm::vec2(1.0f, 0.0f)},
		{glm::vec3( 0.5f,  0.5f, -0.5f), glm::vec3( 1.0f,  0.0f,  0.0f), glm::vec2(1.0f, 1.0f)},
		{glm::vec3( 0.5f,  0.5f,  0.5f), glm::vec3( 1.0f,  0.0f,  0.0f), glm::vec2(0.0f, 1.0f)},

		{glm::vec3( 0.5f, -0.5f, -0.5f), glm::vec3( 0.0f,  0.0f, -1.0f), glm::vec2(0.0f, 0.0f)},
		{glm::vec3(-0.5f, -0.5f, -0.5f), glm::vec3( 0.0f,  0.0f, -1.0f), glm::vec2(1.0f, 0.0f)},
		{glm::vec3(-0.5f,  0.5f, -0.5f), glm::vec3( 0.0f,  0.0f, -1.0f), glm::vec2(1.0f, 1.0f)},
		{glm::vec3( 0.5f,  0.5f, -0.5f), glm::vec3( 0.0f,  0.0f, -1.0f), glm::vec2(0.0f, 1.0f)},

		{glm::vec3(-0.5f, -0.5f, -0.5f), glm::vec3(-1.0f,  0.0f,  0.0f), glm::vec2(0.0f, 0.0f)},
		{glm::vec3(-0.5f, -0.5f,  0.5f), glm::vec3(-1.0f,  0.0f,  0.0f), glm::vec2(1.0f, 0.0f)},
		{glm::vec3(-0.5f,  0.5f,  0.5f), glm::vec3(-1.0f,  0.0f,  0.0f), glm::vec2(1.0f, 1.0f)},
		{glm::vec3(-0.5f,  0.5f, -0.5f), glm::vec3(-1.0f,  0.0f,  0.0f), glm::vec2(0.0f, 1.0f)},

		{glm::vec3(-0.5f,  0.5f,  0.5f), glm::vec3( 0.0f,  1.0f,  0.0f), glm::vec2(0.0f, 0.0f)},
		{glm::vec3( 0.5f,  0.5f,  0.5f), glm::vec3( 0.0f,  1.0f,  0.0f), glm::vec2(1.0f, 0.0f)},
		{glm::vec3( 0.5f,  0.5f, -0.5f), glm::vec3( 0.0f,  1.0f,  0.0f), glm::vec2(1.0f, 1.0f)},
		{glm::vec3(-0.5f,  0.5f, -0.5f), glm::vec3( 0.0f,  1.0f,  0.0f), glm::vec2(0.0f, 1.0f)},

		{glm::vec3(-0.5f, -0.5f, -0.5f), glm::vec3( 0.0f, -1.0f,  0.0f), glm::vec2(0.0f, 0.0f)},
		{glm::vec3( 0.5f, -0.5f, -0.5f), glm::vec3( 0.0f, -1.0f,  0.0f), glm::vec2(1.0f, 0.0f)},
		{glm::vec3( 0.5f, -0.5f,  0.5f), glm::vec3( 0.0f, -1.0f,  0.0f), glm::vec2(1.0f, 1.0f)},
		{glm::vec3(-0.5f, -0.5f,  0.5f), glm::vec3( 0.0f, -1.0f,  0.0f), glm::vec2(0.0f, 1.0f)},
	};

	m_Indices = {
		0, 1, 2,
		2, 3, 0,

		4, 5, 6,
		6, 7, 4,

		8, 9, 10,
		10, 11, 8,

		12, 13, 14,
		14, 15, 12,

		16, 17, 18,
		18, 19, 16,

		20, 21, 22,
		22, 23, 20
	};
	m_Textures = texs;
	SetupMesh();
}

Cube::Cube(const glm::vec3& color)
{
	m_Vertices = {
		//            x      y      z                 x      y      z                u     v
		{glm::vec3(-0.5f, -0.5f,  0.5f), glm::vec3(0.0f,  0.0f,  1.0f), glm::vec2(0.0f, 0.0f)},
		{glm::vec3(0.5f, -0.5f,  0.5f), glm::vec3(0.0f,  0.0f,  1.0f), glm::vec2(1.0f, 0.0f)},
		{glm::vec3(0.5f,  0.5f,  0.5f), glm::vec3(0.0f,  0.0f,  1.0f), glm::vec2(1.0f, 1.0f)},
		{glm::vec3(-0.5f,  0.5f,  0.5f), glm::vec3(0.0f,  0.0f,  1.0f), glm::vec2(0.0f, 1.0f)},

		{glm::vec3(0.5f, -0.5f,  0.5f), glm::vec3(1.0f,  0.0f,  0.0f), glm::vec2(0.0f, 0.0f)},
		{glm::vec3(0.5f, -0.5f, -0.5f), glm::vec3(1.0f,  0.0f,  0.0f), glm::vec2(1.0f, 0.0f)},
		{glm::vec3(0.5f,  0.5f, -0.5f), glm::vec3(1.0f,  0.0f,  0.0f), glm::vec2(1.0f, 1.0f)},
		{glm::vec3(0.5f,  0.5f,  0.5f), glm::vec3(1.0f,  0.0f,  0.0f), glm::vec2(0.0f, 1.0f)},

		{glm::vec3(0.5f, -0.5f, -0.5f), glm::vec3(0.0f,  0.0f, -1.0f), glm::vec2(0.0f, 0.0f)},
		{glm::vec3(-0.5f, -0.5f, -0.5f), glm::vec3(0.0f,  0.0f, -1.0f), glm::vec2(1.0f, 0.0f)},
		{glm::vec3(-0.5f,  0.5f, -0.5f), glm::vec3(0.0f,  0.0f, -1.0f), glm::vec2(1.0f, 1.0f)},
		{glm::vec3(0.5f,  0.5f, -0.5f), glm::vec3(0.0f,  0.0f, -1.0f), glm::vec2(0.0f, 1.0f)},

		{glm::vec3(-0.5f, -0.5f, -0.5f), glm::vec3(-1.0f,  0.0f,  0.0f), glm::vec2(0.0f, 0.0f)},
		{glm::vec3(-0.5f, -0.5f,  0.5f), glm::vec3(-1.0f,  0.0f,  0.0f), glm::vec2(1.0f, 0.0f)},
		{glm::vec3(-0.5f,  0.5f,  0.5f), glm::vec3(-1.0f,  0.0f,  0.0f), glm::vec2(1.0f, 1.0f)},
		{glm::vec3(-0.5f,  0.5f, -0.5f), glm::vec3(-1.0f,  0.0f,  0.0f), glm::vec2(0.0f, 1.0f)},

		{glm::vec3(-0.5f,  0.5f,  0.5f), glm::vec3(0.0f,  1.0f,  0.0f), glm::vec2(0.0f, 0.0f)},
		{glm::vec3(0.5f,  0.5f,  0.5f), glm::vec3(0.0f,  1.0f,  0.0f), glm::vec2(1.0f, 0.0f)},
		{glm::vec3(0.5f,  0.5f, -0.5f), glm::vec3(0.0f,  1.0f,  0.0f), glm::vec2(1.0f, 1.0f)},
		{glm::vec3(-0.5f,  0.5f, -0.5f), glm::vec3(0.0f,  1.0f,  0.0f), glm::vec2(0.0f, 1.0f)},

		{glm::vec3(-0.5f, -0.5f, -0.5f), glm::vec3(0.0f, -1.0f,  0.0f), glm::vec2(0.0f, 0.0f)},
		{glm::vec3(0.5f, -0.5f, -0.5f), glm::vec3(0.0f, -1.0f,  0.0f), glm::vec2(1.0f, 0.0f)},
		{glm::vec3(0.5f, -0.5f,  0.5f), glm::vec3(0.0f, -1.0f,  0.0f), glm::vec2(1.0f, 1.0f)},
		{glm::vec3(-0.5f, -0.5f,  0.5f), glm::vec3(0.0f, -1.0f,  0.0f), glm::vec2(0.0f, 1.0f)},
	};

	m_Indices = {
		0, 1, 2,
		2, 3, 0,

		4, 5, 6,
		6, 7, 4,

		8, 9, 10,
		10, 11, 8,

		12, 13, 14,
		14, 15, 12,

		16, 17, 18,
		18, 19, 16,

		20, 21, 22,
		22, 23, 20
	};

	m_Textures = std::vector<Ref<Texture>>(0);
	m_Color = color;
	SetupMesh();
}

Sphere::Sphere(const glm::vec3& color, int vdivs, int hdivs)
{
	for (float phi = 0.0f; phi < pi + 0.001f; phi += pi / vdivs) {
		for (float theta = 0.0f; theta < tau + 0.001f; theta += tau / hdivs) {
			glm::vec3 pos;
			pos.x = std::sinf(phi) * std::cosf(theta);
			pos.y = std::sinf(phi) * std::sinf(theta);
			pos.z = std::cosf(phi);
			m_Vertices.push_back({ 0.5f * pos, pos, glm::vec2(phi / pi, theta / tau) });
		}
	}

	for (int i = 0; i < m_Vertices.size() - hdivs; i++) {
		m_Indices.push_back(i);
		m_Indices.push_back((i + 1) / hdivs * hdivs + (i + 1) % hdivs);
		m_Indices.push_back((i + 1) / hdivs * hdivs + (i + 1) % hdivs + hdivs);

		m_Indices.push_back((i + 1) / hdivs * hdivs + (i + 1) % hdivs + hdivs);
		m_Indices.push_back(i + hdivs);
		m_Indices.push_back(i);

	}

	m_Textures = std::vector<Ref<Texture>>(0);
	m_Color = color;
	SetupMesh();
}

Sphere::Sphere(const std::vector<Ref<Texture>>& texs, int vdivs, int hdivs)
{
	for (float phi = 0.0f; phi < pi + 0.001f; phi += pi / vdivs) {
		for (float theta = 0.0f; theta < tau + 0.001f; theta += tau / hdivs) {
			glm::vec3 pos;
			pos.x = std::sinf(phi) * std::cosf(theta);
			pos.y = std::sinf(phi) * std::sinf(theta);
			pos.z = std::cosf(phi);
			m_Vertices.push_back({ 0.5f * pos, pos, glm::vec2(phi / pi, theta / tau) });
		}
	}

	for (int i = 0; i < m_Vertices.size() - hdivs; i++) {
		m_Indices.push_back(i);
		m_Indices.push_back((i + 1) / hdivs * hdivs + (i + 1) % hdivs);
		m_Indices.push_back((i + 1) / hdivs * hdivs + (i + 1) % hdivs + hdivs);

		m_Indices.push_back((i + 1) / hdivs * hdivs + (i + 1) % hdivs + hdivs);
		m_Indices.push_back(i + hdivs);
		m_Indices.push_back(i);

	}

	m_Textures = texs;
	SetupMesh();
}
