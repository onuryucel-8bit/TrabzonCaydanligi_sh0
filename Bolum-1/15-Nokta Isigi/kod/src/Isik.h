#pragma once

#include <glm/glm/glm.hpp>

struct Isik
{
    glm::vec3 m_pos;
    glm::vec3 m_renk;

    float m_ambient;
    float m_specularStrength;
    float m_specPow;

    float m_constant;
    float m_linear;
    float m_quadratic;
};