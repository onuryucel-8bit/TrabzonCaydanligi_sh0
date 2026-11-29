#pragma once

#include <glad/glad.h>

class VertexArrayObject
{
public:
	~VertexArrayObject();
	void genBuffer();

	/*
	index: verinin koyulcagi adres
	size: verinin boyutu float ise => sizeof(float) glm::vec3 => sizeof(glm::vec3) ...
	stride: dizinin boyutu bayt olarak float 3 nokta ise => 3 * sizeof(float) 3 nokta 2 kaplama 5 * sizeof(float)
	offset: verinin baslangic konumu 3 nokta 2 kaplama : nokta icin 0 kaplama icin 3 * sizeof(float)
	[0,1,2,3,4| 5,6,7,8,9
	[x,y,z,u,v][x,y,z,u,v]
	*/
	void loadAttrib(GLuint index, GLint size, GLsizei stride, size_t offset);
	void unbind();
	void bind();

	GLuint m_id;
};