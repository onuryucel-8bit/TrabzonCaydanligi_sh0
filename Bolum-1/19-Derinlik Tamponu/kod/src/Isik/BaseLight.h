#pragma once

#include <glm/glm/glm.hpp>

#include "Shader/Shader.h"

struct LightBase
{
    virtual ~LightBase() = default;

    glm::vec3 m_pos;
    glm::vec3 m_renk;
    
    //float m_specularStrength;
    //float m_specPow;

    float m_shininess = 0;

    glm::vec3 m_ambient = glm::vec3(0.5);
    glm::vec3 m_diffuse = glm::vec3(0.5);
    glm::vec3 m_specular = glm::vec3(0.5);
};

struct DirectionalLight : public LightBase
{
    glm::vec3 m_direction;
};

struct PointLight : public LightBase
{    
    float m_upConst = 0.0f;
    float m_constant = 0.0f;
    float m_linear = 0.2f;
    float m_quadratic = 0.5f;
};

struct SpotLight : public LightBase
{    
    glm::vec3 m_direction;
    
    float m_constant = 0.5f;
    float m_linear = 2.5f;
    float m_quadratic = 0.5f;

    float m_cutOff;
    float m_outerCutOff;

    float m_yav;
    float m_pitch;
    //TODO gerek varmi ?_?
    float m_roll;
};

enum class LightType
{
    Directional,
    Point,
    Spot
};

