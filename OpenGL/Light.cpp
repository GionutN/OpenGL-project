#include "Light.h"

DirectionalLight::DirectionalLight(int index, const glm::vec3& col, const glm::vec3& dir)
	:
	Light(col),
	m_Direction(dir)
{
	m_Index = clamp(index, 0, MaxDirLights - 1);
	m_Type = "dirlight[" + std::to_string(m_Index) + "].";
}

void DirectionalLight::PassToShader(Ref<Shader> shader)
{
	std::string uniform = m_Type + "color";
	shader->SetUniform3f(uniform, m_Color);

	uniform = m_Type + "direction";
	shader->SetUniform3f(uniform, m_Direction);
}

PointLight::PointLight(int index, const glm::vec3& col, const glm::vec3& pos, float ct, float lin, float qdr)
	:
	Light(col),
	m_Position(pos),
	m_Constant(ct),
	m_Linear(lin),
	m_Quadratic(qdr)
{
	m_Index = clamp(index, 0, MaxPointLights);
	m_Type = "pointlight[" + std::to_string(m_Index) + "].";
}

void PointLight::PassToShader(Ref<Shader> shader)
{
	std::string uniform = m_Type + "color";
	shader->SetUniform3f(uniform, m_Color);
	uniform = m_Type + "position";
	shader->SetUniform3f(uniform, m_Position);
	uniform = m_Type + "constant";
	shader->SetUniform1f(uniform, m_Constant);
	uniform = m_Type + "linear";
	shader->SetUniform1f(uniform, m_Linear);
	uniform = m_Type + "quadratic";
	shader->SetUniform1f(uniform, m_Quadratic);
}

void PointLight::SetPosition(const glm::vec3& pos, Ref<Shader> shader)
{
	m_Position = pos;
	std::string uniform = m_Type + "position";
	shader->SetUniform3f(uniform, m_Position);
}

SpotLight::SpotLight(int index, const glm::vec3& col, const glm::vec3& pos, const glm::vec3& dir, 
	float icutOff, float ocutOff, float ct, float lin, float qdr) 
	:
	Light(col),
	m_Position(pos),
	m_Direction(dir),
	m_Constant(ct),
	m_Linear(lin),
	m_Quadratic(qdr)
{
	if (icutOff < ocutOff)  // cos is descending on [0, pi]
		std::swap(icutOff, ocutOff);
	m_ICutOff = icutOff;
	m_OCutOff = ocutOff;

	m_Index = clamp(index, 0, MaxSpotLights);
	m_Type = "spotlight[" + std::to_string(m_Index) + "].";
}

void SpotLight::PassToShader(Ref<Shader> shader)
{
	std::string uniform = m_Type + "color";
	shader->SetUniform3f(uniform, m_Color);
	uniform = m_Type + "position";
	shader->SetUniform3f(uniform, m_Position);
	uniform = m_Type + "direction";
	shader->SetUniform3f(uniform, m_Direction);
	uniform = m_Type + "icutOff";
	shader->SetUniform1f(uniform, m_ICutOff);
	uniform = m_Type + "ocutOff";
	shader->SetUniform1f(uniform, m_OCutOff);
	uniform = m_Type + "constant";
	shader->SetUniform1f(uniform, m_Constant);
	uniform = m_Type + "linear";
	shader->SetUniform1f(uniform, m_Linear);
	uniform = m_Type + "quadratic";
	shader->SetUniform1f(uniform, m_Quadratic);
}

void SpotLight::SetPosition(const glm::vec3& pos, Ref<Shader> shader)
{
	m_Position = pos;
	std::string uniform = m_Type + "position";
	shader->SetUniform3f(uniform, m_Position);
}

void SpotLight::SetDirection(const glm::vec3& dir, Ref<Shader> shader)
{
	m_Direction = dir;
	std::string uniform = m_Type + "direction";
	shader->SetUniform3f(uniform, m_Direction);
}
