#pragma once

#include "pch.h"

#include <stb_image.h>

class Texture
{
public:
	void generate();
	void loadTexture(std::string path);
	
	GLuint m_id;	
};