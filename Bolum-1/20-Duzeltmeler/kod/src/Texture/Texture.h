#pragma once

#include "pch.h"

#include <stb_image.h>

class Texture
{
public:
	Texture();
	void generate();
	void bind(GLint slot);
	void loadTexture(std::string path);
	
	GLuint m_id;	
};