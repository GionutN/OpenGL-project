#include "Application.h"

#include <glew.h>
#include <glfw3.h>

#include <iostream>

#include "Random.h"

void FramebufferSizeCallback(GLFWwindow* wnd, int width, int height)
{
	glViewport(0, 0, Application::Width, Application::Height);
}

static float lastx = Application::Width / 2.0f;
static float lasty = Application::Height / 2.0f;
static float deltax = 0, deltay = 0;
void MouseCallback(GLFWwindow* wnd, double xpos, double ypos) {
	float x0 = (float)xpos;
	float y0 = (float)ypos;

	deltax = x0 - lastx;
	deltay = lasty - y0;

	lastx = x0;
	lasty = y0;
}

// GLFW and GLEW initialization code
Application::Application(const char* name) :
	cam(glm::vec3(0.0f, 0.0f, 3.0f))
{
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	m_Window = glfwCreateWindow(Width, Height, name, nullptr, nullptr);
	if (!m_Window)
	{
		std::cout << "Failed to create a GLFW window" << std::endl;
	}
	glfwMakeContextCurrent(m_Window);
	glfwSetFramebufferSizeCallback(m_Window, FramebufferSizeCallback);
	glfwSetCursorPosCallback(m_Window, MouseCallback);

	if (glewInit() != GLEW_OK)
	{
		std::cout << "Failed to initialize GLEW" << std::endl;
	}

	glEnable(GL_DEPTH_TEST);
	glEnable(GL_STENCIL_TEST);
	glEnable(GL_BLEND);
	//glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);
	glFrontFace(GL_CCW);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glClearColor(s_ClearColor[0], s_ClearColor[1], s_ClearColor[2], 1.0f);
	glDepthFunc(GL_LESS);
	m_LastFrame = (float)glfwGetTime();
	Random::Init();

	for (int i = 0; i < 16; i++) {
		grasspos[i] = Random::GetVector(-3.5f, 3.5f);
		grasspos[i].y = 0.0f;
	}

	// textures, shaders and objects creation
	shader = std::make_shared<Shader>("Vertex.glsl", "Fragment.glsl");
	flatShader = std::make_shared<Shader>("Vertex.glsl", "FlatFrag.glsl");
	windowShader = std::make_shared<Shader>("Vertex.glsl", "WindowShaderFrag.glsl");
	windowShader->SetUniform2f("viewport", glm::vec2((float)Width, (float)Height));
	shader->SetUniform2f("viewport", glm::vec2((float)Width, (float)Height));

	texs.push_back(std::make_shared<Texture>("..\\Assets\\metal.png"));
	texs.push_back(std::make_shared<Texture>("..\\Assets\\marble.jpg"));
	texs.push_back(std::make_shared<Texture>("..\\Assets\\galaxy.jpg"));
	texs.push_back(std::make_shared<Texture>("..\\Assets\\grass.png"));
	texs.push_back(std::make_shared<Texture>("..\\Assets\\window.png"));

	shader->SetUniform1i("maps.diffuse", 0);
	shader->SetUniform1i("maps.specular", 1);
	shader->SetUniform1i("maps.emissive", 2);
	shader->SetUniform1i("spotlight[0].mask", 3);

	flatShader->SetUniform1i("maps.diffuse", 0);
	flatShader->SetUniform1i("maps.emissive", 2);

	windowShader->SetUniform1i("window", 0);

	//cube = std::make_shared<Cube>(glm::vec3(0.0f, 0.51f, 0.51f));
	std::vector<Ref<Texture>> portaltex = { texs[2] };
	std::vector<Ref<Texture>> planetex = { texs[0] };
	std::vector<Ref<Texture>> cubetex = { texs[1] };
	std::vector<Ref<Texture>> grasstex = { texs[3] };
	portal = std::make_shared<Quad>(portaltex);
	plane = std::make_shared<Quad>(planetex);
	grass = std::make_shared<Quad>(grasstex);
	//sphere = std::make_shared<Sphere>(glm::vec3(0.0f, 0.51f, 0.51f), 16, 32);
	sphere = std::make_shared<Sphere>(glm::vec3(0.0f, 0.51f, 0.51f), 16, 32);
	cube = std::make_shared<Cube>(cubetex);
	light = std::make_shared<Cube>(glm::vec3(1.0f));
	light->SetPosition(glm::vec3(-1.0f, 1.0f, -1.0f));

	glm::vec3 lightCol = glm::vec3(1.0f, 1.0f, 1.0f);
	dirlights.push_back(std::make_shared<DirectionalLight>(0, lightCol, glm::vec3(1.0f, -1.0f, -1.0f)));
	for (int i = 0; i < dirlights.size(); i++) {
		dirlights[i]->PassToShader(shader);
	}

	//pointlights.push_back(std::make_shared<PointLight>(0, lightCol, light->GetPosition(), 1.0f, 0.14f, 0.07f));
	//for (int i = 0; i < pointlights.size(); i++) {
	//	pointlights[i]->PassToShader(shader);
	//}

	spotlights.push_back(std::make_shared<SpotLight>(0, lightCol, cam.GetPosition(), cam.GetDirection(),
		std::cosf(glm::radians(8.0f)), std::cosf(glm::radians(15.0f)), 1.0f, 0.07f, 0.017f));
	for (int i = 0; i < spotlights.size(); i++) {
		spotlights[i]->PassToShader(shader);
	}

	shader->SetUniform3i("nlights", dirlights.size(), pointlights.size(), spotlights.size());
	lightShader = std::make_shared<Shader>("Vertex.glsl", "LightFrag.glsl");

	glm::mat4 projection = glm::mat4(1.0f);
	projection = glm::perspective(glm::radians(45.0f), (float)Width / (float)Height, 0.1f, 100.0f);

	shader->SetUniformMatrix4f("projection", projection);
	lightShader->SetUniformMatrix4f("projection", projection);
	flatShader->SetUniformMatrix4f("projection", projection);
	windowShader->SetUniformMatrix4f("projection", projection);
	usedShader = shader;
}

Application::~Application()
{
	glfwTerminate();
}

void Application::Run()
{
	//basic game loop
	while (!glfwWindowShouldClose(m_Window)) {
		BeginFrame();
		UpdateFrame();
		DrawFrame();
		EndFrame();
	}
}

void Application::BeginFrame()
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
	glStencilMask(0);  // disable writing to the stencil buffer before drawing the outline
}

void Application::UpdateFrame()
{
	shader->SetUniform1f("time", (float)glfwGetTime());
	float crtFrame = (float)glfwGetTime();
	float dt = crtFrame - m_LastFrame;
	m_LastFrame = crtFrame;

	if (glfwGetKey(m_Window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(m_Window, GLFW_TRUE);

	// flashlight
	bool flashlighton = ToggleKey(GLFW_KEY_F);
	if (flashlighton) {
		shader->SetUniform3f("spotlight[0].color", glm::vec3(1.0f));
		shader->SetUniform3i("nlights", dirlights.size(), pointlights.size(), spotlights.size());
	}
	else {
		shader->SetUniform3f("spotlight[0].color", glm::vec3(0.0f));
		shader->SetUniform3i("nlights", dirlights.size(), pointlights.size(), spotlights.size() - 1);
	}

	// wireframe
	if (glfwGetKey(m_Window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS) {
		ToggleKey(GLFW_KEY_P) ? glPolygonMode(GL_FRONT_AND_BACK, GL_LINE) : glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	}

	// camera update checks
	glm::vec3 camMovDir = glm::vec3(0.0f);  // x used for direction, y for right and z for up
	glm::vec2 lookDir = glm::vec2(0.0f);
	if (glfwGetMouseButton(m_Window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS) {
		if (glfwGetKey(m_Window, GLFW_KEY_W) == GLFW_PRESS)
			camMovDir.x = 1.0f;
		if (glfwGetKey(m_Window, GLFW_KEY_S) == GLFW_PRESS)
			camMovDir.x = -1.0f;
		if (glfwGetKey(m_Window, GLFW_KEY_D) == GLFW_PRESS)
			camMovDir.y = 1.0f;
		if (glfwGetKey(m_Window, GLFW_KEY_A) == GLFW_PRESS)
			camMovDir.y = -1.0f;
		if (glfwGetKey(m_Window, GLFW_KEY_E) == GLFW_PRESS)
			camMovDir.z = 1.0f;
		if (glfwGetKey(m_Window, GLFW_KEY_Q) == GLFW_PRESS)
			camMovDir.z = -1.0f;
		lookDir = glm::vec2(deltax, deltay);
		deltax = deltay = 0;
	}

	cam.Update(lookDir, camMovDir, dt);
	shader->SetUniformMatrix4f("view", cam.GetViewMatrix());
	shader->SetUniform3f("eyePos", cam.GetPosition());
	spotlights.back()->SetPosition(cam.GetPosition(), shader);
	spotlights.back()->SetDirection(cam.GetDirection(), shader);

	lightShader->SetUniformMatrix4f("view", cam.GetViewMatrix());
	flatShader->SetUniformMatrix4f("view", cam.GetViewMatrix());
	windowShader->SetUniformMatrix4f("view", cam.GetViewMatrix());

	// sort translucent objects
	/*sort.clear();
	for (int i = 0; i < 16; i++) {
		glm::vec3 base = grasspos[i] - cam.GetPosition();
		float len = glm::dot(base, base);
		sort[len] = grasspos[i];
	}*/
}

void Application::DrawFrame()
{
	glm::mat4 lightTransform = glm::mat4(1.0f);
	lightTransform = glm::translate(lightTransform, light->GetPosition());
	lightTransform = glm::scale(lightTransform, glm::vec3(0.2));
	//light->Draw(lightShader, lightTransform);
	if (glfwGetKey(m_Window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
		ToggleKey(GLFW_KEY_L) ? usedShader = flatShader : usedShader = shader;

	sphere->Draw(usedShader, lightTransform);

	glm::mat4 planetransform = glm::mat4(1.0f);
	planetransform = glm::translate(planetransform, glm::vec3(0.0f, -0.5f, 0.0f));
	planetransform = glm::rotate(planetransform, -pi_2, glm::vec3(1.0f, 0.0f, 0.0f));
	planetransform = glm::scale(planetransform, glm::vec3(8.0f));
	plane->Draw(usedShader, planetransform);  // render the floor without outlining

	glm::mat4 portaltr = glm::mat4(1.0f);
	portaltr = glm::translate(portaltr, glm::vec3(0.0f, -0.45f, 0.0f));
	portaltr = glm::rotate(portaltr, -pi_2, glm::vec3(1.0f, 0.0f, 0.0f));
	portal->Draw(windowShader, portaltr);

	// draw the objects as usual, updating the stencil buffer
	// draw the outline of the objects
	glStencilMask(0xFF);  // enable writing to the stencil buffer
	glStencilFunc(GL_ALWAYS, 1, 0xFF);
	glStencilOp(GL_KEEP, GL_REPLACE, GL_REPLACE);  // update the stencil buffer
	// write to the buffer even if the depth test fails
	// to draw the outline even though the object is obstructed
	for (int i = 0; i < 4; i++) {
		glm::mat4 transform = glm::mat4(1.0f);
		transform = glm::translate(transform, positions[i]);
		cube->Draw(usedShader, transform);
	}

	glStencilMask(0);  // disable writing to the stencil buffer
	glStencilFunc(GL_NOTEQUAL, 1, 0xFF);  // discard the fragments that lie on top of the drawn object
	glDisable(GL_DEPTH_TEST);  // output the outline wherever the object is
	for (int i = 0; i < 4; i++) {
		glm::mat4 transform = glm::mat4(1.0f);
		transform = glm::translate(transform, positions[i]);
		transform = glm::scale(transform, glm::vec3(1.01f));
		cube->Draw(lightShader, transform);
	}

	// reenable depth and stencil testing/writing
	glStencilMask(0xFF);
	glStencilFunc(GL_ALWAYS, 1, 0xFF);
	glEnable(GL_DEPTH_TEST);

	for (int i = 0; i < numgrass; i++)
		grass->Draw(flatShader, GetBillboardTransform(grasspos[i]));

	// draw translucent objects
	for (std::map<float, glm::vec3>::reverse_iterator i = sort.rbegin(); i != sort.rend(); i++) {
		grass->Draw(flatShader, GetBillboardTransform(i->second));
	}
}

void Application::EndFrame()
{
	glfwSwapBuffers(m_Window);
	glfwPollEvents();
}

bool Application::ToggleKey(int key)
{
	static bool pressedlastframe['Z' - 'A' + 1] = { false };
	static bool on['Z' - 'A' + 1] = { false };
	if (glfwGetKey(m_Window, key) == GLFW_PRESS) {
		if (pressedlastframe[key - 'A']);
		else {
			pressedlastframe[key - 'A'] = true;
			if (on[key - 'A']) {
				on[key - 'A'] = false;
			}
			else {
				on[key - 'A'] = true;
			}
		}
	}
	else
		pressedlastframe[key - 'A'] = false;

	return on[key - 'A'];
}

glm::mat4 Application::GetBillboardTransform(const glm::vec3& position)
{
	glm::mat4 transform = glm::mat4(1.0f);
	transform = glm::translate(transform, position);

	glm::vec3 campos = glm::vec3(cam.GetPosition().x, 0.0f, cam.GetPosition().z) - position;
	campos = glm::normalize(campos);
	float arg = std::acosf(dot(campos, glm::vec3(0.0f, 0.0f, 1.0f)));
	if (campos.x < 0.0f) {
		arg = -arg;
	}
	transform = glm::rotate(transform, arg, glm::vec3(0.0f, 1.0f, 0.0f));

	return transform;
}
