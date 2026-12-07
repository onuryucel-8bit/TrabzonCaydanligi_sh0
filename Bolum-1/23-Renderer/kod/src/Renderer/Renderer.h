#pragma once

#include "pch.h"

#include "../Kamera/Camera.h"
#include "../Renderable.h"

class Renderer
{
public:
	void clearColorBuffer(float r, float g, float b, float a);
	void clear();

	//derinlik tamponunu ac
	void enableDepth();

	void draw(Renderable& object);

	Camera m_camera;
	glm::mat4x4 m_projection;
};