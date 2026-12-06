#pragma once

#include "pch.h"

#include <stb_image.h>

enum class TextureFilter : GLint
{
	Nearest = GL_NEAREST,
	Linear = GL_LINEAR

};

class Texture
{
public:
	Texture();
	void generate();
	void bind(GLint slot);
	void loadTexture(std::string path, TextureFilter minFilter = TextureFilter::Nearest, TextureFilter maxFilter = TextureFilter::Nearest);
	
	GLuint m_id;	
};