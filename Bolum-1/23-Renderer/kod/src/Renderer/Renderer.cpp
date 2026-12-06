#include "Renderer.h"

void Renderer::clearColorBuffer(float r, float g, float b, float a)
{
	glad_glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
}

void Renderer::clear()
{
	glad_glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::draw(Renderable& object)
{
	
}