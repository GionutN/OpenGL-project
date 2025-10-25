#include "Camera.h"

#include <cmath>

Camera::Camera(const glm::vec3& pos) :
	m_Position(pos)
{
	m_Direction = glm::vec3(0.0f, 0.0f, -1.0f);
	m_Right = glm::cross(m_Direction, Up);
}

void Camera::Update(glm::vec2& lookd, glm::vec3& dir, float dt)
{
	// update the direction vector
	float xoffset = m_Sensitivity * lookd.x;
	float yoffset = m_Sensitivity * lookd.y;

	m_Yaw += xoffset;
	m_Yaw = std::fmodf(m_Yaw, 360.0f);

	m_Pitch += yoffset;
	if (m_Pitch > 85.0f)
		m_Pitch = 85.0f;
	if (m_Pitch < -85.0f)
		m_Pitch = -85.0f;

	m_Direction.x = std::cosf(glm::radians(m_Pitch)) * std::cosf(glm::radians(m_Yaw));
	m_Direction.y = std::sinf(glm::radians(m_Pitch));
	m_Direction.z = std::cosf(glm::radians(m_Pitch)) * std::sinf(glm::radians(m_Yaw));
	m_Right = glm::cross(m_Direction, Up);
	m_Right = glm::normalize(m_Right);

	// x for forward, y for right, z for up
	if (glm::dot(dir, dir) != 0.0f)
		dir = glm::normalize(dir);
	// update the position
	m_Position += m_Speed * dt * (dir.x * m_Direction + dir.y * m_Right + dir.z * Up);
}
