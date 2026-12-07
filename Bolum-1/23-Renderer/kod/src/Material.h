#pragma once

#include <glm/glm/glm.hpp>

#include "Texture/Texture.h"

enum class MaterialType
{
    //gerek varmi? cunku material = nullptr draw icinde kontrol edilmekte nullptr? ise switch kismini es geciyor
    //uniform u_color icin lazim olabilir
    //renkli kup vb. cizmek icin
    None,
    //sadece kaplama varsa isigin etkisi sifir
    Textured,
    //isik bu zimbirtiya vuruyorsa
    Light
};

struct Material
{    
    Texture m_diffuse;
    Texture m_specular;

    float m_shininess = 0;
    //..disarda kalsin
    //MaterialType m_type = MaterialType::None;
};
