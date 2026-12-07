#pragma once

#include "pch.h"
#include "Renderable.h"

class Cube : public Renderable
{
public:
	Cube();
	~Cube();

	void draw(glm::mat4x4 view, glm::mat4x4& projection) override;
	glm::vec3& setPosition();
	glm::vec3& setScale();
	glm::vec3& setRot();

	glm::vec3 m_color = glm::vec3(1.0f, 0.0f, 0.0f);
	
private:

};

