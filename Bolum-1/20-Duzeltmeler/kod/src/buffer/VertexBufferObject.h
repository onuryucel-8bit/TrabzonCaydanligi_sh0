#pragma once

#include <glad/glad.h>

#include "../Vertex.h"

class VertexBufferObject
{
public:

	VertexBufferObject() = default;
	~VertexBufferObject();

	//yeni objeye atamayi engeller
	//VertexBufferObject a;
	//VertexBufferObject b = a;
	VertexBufferObject(const VertexBufferObject&) = delete;

	//atamayi engeller
	/*
	VertexBufferObject a;
	VertexBufferObject b;
	a = b;
	*/
	VertexBufferObject& operator=(const VertexBufferObject&) = delete;

	//atama yaparken std::move kullan
	/* ornek
	VertexBufferObject a;
    VertexBufferObject b = std::move(a);
	*/
	VertexBufferObject(VertexBufferObject&& other) noexcept;

	/* a icindeki id silinir b ye kopyalanir
	VertexBufferObject a;
    VertexBufferObject b;
    b = std::move(a);
	*/
	VertexBufferObject& operator=(VertexBufferObject&& other) noexcept;

	void genBuffer();
	void loadData(GLsizeiptr size, float* data);
	void loadData(GLsizeiptr size, glm::vec3* data);
	void loadData(GLsizeiptr size, Vertex* data);

	void unbind();

	GLuint m_id;
};