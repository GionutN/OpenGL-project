#pragma once

#include <string>

#include <glm/glm.hpp>

#include "Shader.h"

class Light
{
public:
	Light(const glm::vec3& color) : m_Color(color) {}

	virtual void PassToShader(Ref<Shader> shader) {}

protected:
	glm::vec3 m_Color;
	std::string m_Type;
	int m_Index;

};

class DirectionalLight : public Light
{
public:
	DirectionalLight(int index, const glm::vec3& col, const glm::vec3& dir);

	void PassToShader(Ref<Shader> shader) override;

public:
	static constexpr int MaxDirLights = 3;

private:
	glm::vec3 m_Direction;

};

class PointLight : public Light
{
public:
	PointLight(int index, const glm::vec3& col, const glm::vec3& pos, float ct, float lin, float qdr);

	void PassToShader(Ref<Shader> shader) override;

	void SetPosition(const glm::vec3& pos, Ref<Shader> shader);

public:
	static constexpr int MaxPointLights = 8;

private:
	glm::vec3 m_Position;
	float m_Constant;
	float m_Linear;
	float m_Quadratic;

};

class SpotLight : public Light 
{
public:
	SpotLight(int index, const glm::vec3& col, const glm::vec3& pos, const glm::vec3& dir, float icutOff,
		float ocutOff, float ct, float lin, float qdr);

	void PassToShader(Ref<Shader> shader) override;

	void SetPosition(const glm::vec3& pos, Ref<Shader> shader);
	void SetDirection(const glm::vec3& dir, Ref<Shader> shader);

public:
	static constexpr int MaxSpotLights = 3;

private:
	glm::vec3 m_Position;
	glm::vec3 m_Direction;
	float m_ICutOff;
	float m_OCutOff;

	float m_Constant;
	float m_Linear;
	float m_Quadratic;

};