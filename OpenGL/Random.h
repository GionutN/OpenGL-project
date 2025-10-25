#pragma once

#include <random>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Random
{
public:
	static void Init();

	static float GetFloat(float min = 0.0f, float max = 1.0f);
	static int GetInt(int min = 0, int max = INT32_MAX);

	static glm::vec3 GetVector(float min = 0.0f, float max = 1.0f);

};