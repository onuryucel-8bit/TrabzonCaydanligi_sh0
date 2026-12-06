#pragma once

#include <glm/glm/glm.hpp>

#include "Texture/Texture.h"

struct Material
{    
    Texture m_diffuse;
    Texture m_specular;

    float m_shininess = 0;
};
