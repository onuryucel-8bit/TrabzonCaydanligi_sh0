#pragma once

#include "pch.h"

#include "Vertex.h"
#include "buffer/VertexArrayObject.h"
#include "buffer/VertexBufferObject.h"
#include "Shader/Shader.h"
#include "RenderStats.h"

class Mesh
{
public:

	Mesh();	

	Mesh(const Mesh&) = delete;
	Mesh& operator=(const Mesh&) = delete;

	Mesh(Mesh&& other) noexcept;
	Mesh& operator=(Mesh&& other) noexcept;

	void loadMesh(std::vector<Vertex>&& vertices);
	void updateVBO(std::vector<Vertex>& vertices);
	void draw(Shader& shader, GLenum mode = GL_TRIANGLES);

	//std::vector<Vertex> m_vertices;
	
	size_t m_count = 0;
	

	glm::vec3 m_pos;
	glm::vec3 m_scale;
	glm::vec3 m_rot;

	VertexArrayObject vao;
	VertexBufferObject vbo;
};