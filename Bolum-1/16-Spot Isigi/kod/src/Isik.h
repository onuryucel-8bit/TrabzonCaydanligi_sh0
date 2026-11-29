#pragma once

#include <glm/glm/glm.hpp>

struct Isik
{
    glm::vec3 m_pos;
    glm::vec3 m_renk;
    glm::vec3 m_direction;

    float m_ambient;
    float m_specularStrength;
    float m_specPow;

    float m_constant;
    float m_linear;
    float m_quadratic;

    float m_cutOff;
    float m_outerCutOff;

    float m_yav;
    float m_pitch;
    float m_roll;
};