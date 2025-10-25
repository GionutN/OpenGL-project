#pragma once

struct GLFWwindow;

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <map>

#include "Camera.h"

#include "Shader.h"
#include "Texture.h"
#include "Mesh.h"
#include "Light.h"

class Application
{
public:
	Application(const char* name);
	~Application();

	void Run();

private:
	void BeginFrame();
	void UpdateFrame();
	void DrawFrame();
	void EndFrame();

	bool ToggleKey(int key);

	glm::mat4 GetBillboardTransform(const glm::vec3& position);

public:
	static constexpr int Width = 800;
	static constexpr int Height = 600;

private:
	GLFWwindow* m_Window = nullptr;
	Camera cam;
	glm::vec3 s_ClearColor = { 0.1f, 0.1f, 0.1f };
	float m_LastFrame;

	glm::vec3 positions[4] = {
	glm::vec3(-1.3f,  1.001f, 1.0f),
	glm::vec3(-1.3f,  0.001f, 1.0f),
	glm::vec3(3.0f,  1.001f, -2.0f),
	glm::vec3(3.0f,  0.001f, -2.0f),
	};

	const int numgrass = 16;
	glm::vec3 grasspos[16];
	std::map<float, glm::vec3> sort;

	Ref<Quad> plane, portal, grass, win;
    Ref<Cube> light;
    Ref<Cube> cube;
	Ref<Sphere> sphere;

	std::vector<Ref<DirectionalLight>> dirlights;
	std::vector<Ref<PointLight>> pointlights;
	std::vector<Ref<SpotLight>> spotlights;

	Ref<Shader> shader;
	Ref<Shader> lightShader;
	Ref<Shader> flatShader;
	Ref<Shader> usedShader;
	Ref<Shader> windowShader;
	std::vector<Ref<Texture>> texs;
};