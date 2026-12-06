#pragma once

#include "pch.h"

#include "Vertex.h"
#include "buffer/VertexArrayObject.h"
#include "buffer/VertexBufferObject.h"
#include "Shader/Shader.h"

class Mesh
{
public:

	Mesh();	

	void init();
	void updateVBO(std::vector<Vertex>& vertices);
	void draw(Shader& shader);

	std::vector<Vertex> m_vertices;
	
	glm::vec3 m_pos;
	glm::vec3 m_scale;
	glm::vec3 m_rot;

	VertexArrayObject vao;
	VertexBufferObject vbo;
};