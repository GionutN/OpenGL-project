#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera
{
public:
	Camera(const glm::vec3& pos);

	void Update(glm::vec2& lookd, glm::vec3& dir, float dt);

	glm::vec3 GetPosition() { return m_Position; }
	glm::vec3 GetDirection() { return m_Direction; }
	glm::mat4 GetViewMatrix() { return glm::lookAt(m_Position, m_Position + m_Direction, Up); }

public:
	static constexpr glm::vec3 Up = { 0.0f, 1.0f, 0.0f };

private:
	glm::vec3 m_Position;
	glm::vec3 m_Direction;
	glm::vec3 m_Right;

	float m_Speed = 2.5f;
	float m_Sensitivity = 0.1f;
	float m_Pitch = 0.0f;
	float m_Yaw = 270.0f;

};