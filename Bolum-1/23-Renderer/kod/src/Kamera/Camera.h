#pragma once

#include <glm/glm/glm.hpp>
#include <glm/glm/gtc/matrix_transform.hpp>

using Radian = float;

class Camera
{
public:
	Camera();
	~Camera();

	glm::mat4x4 getView();
		
	glm::vec3 m_position = { 0,0,0 };
	glm::vec3 m_direction = { 0,0,0 };
	glm::vec3 m_forwardVel = { 0,0,0 };
	float m_yav = 0;
	float m_pitch = 0;

	float m_rotSpeed = 30.0f;
	float m_speed = 100.0f;
	float m_znear = 0.5f;
	float m_zfar = 100.0f;
	Radian m_FOV = glm::radians(45.0f);
private:

};
