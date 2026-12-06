#include "Camera.h"

Camera::Camera()
{
	
}

Camera::~Camera()
{}

glm::mat4x4 Camera::getView()
{
    glm::vec3 target(0.0f, 0.0f, 1.0f);
    glm::vec3 upDirection(0.0f, 1.0f, 0.0f);
    glm::mat4x4 cameraRot_yaw = glm::rotate(glm::mat4x4(1.0f), m_yav, glm::vec3(0.0f, 1.0f, 0.0f));
    glm::mat4x4 cameraRot_pitch = glm::rotate(cameraRot_yaw, m_pitch, glm::vec3(1.0f, 0.0f, 0.0f));

    m_direction = glm::vec3(cameraRot_pitch * glm::vec4(target, 0.0f));

    target = m_position + m_direction;
    return glm::lookAt(m_position, target, upDirection);
}


