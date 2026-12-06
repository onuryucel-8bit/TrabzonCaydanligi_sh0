#pragma once

#include <glm/glm/glm.hpp>

#include "Texture/Texture.h"

struct Material
{
    Texture diffuse;
    Texture m_diffuse;
    glm::vec3 m_specular;

    float m_shininess;
};
