#pragma once

#include <glad/glad.h>

#include "../Vertex.h"

class VertexBufferObject
{
public:
	~VertexBufferObject();

	void genBuffer();
	void loadData(GLsizeiptr size, float* data);
	void loadData(GLsizeiptr size, glm::vec3* data);
	void loadData(GLsizeiptr size, Vertex* data);

	void unbind();

	GLuint m_id = 0;
};