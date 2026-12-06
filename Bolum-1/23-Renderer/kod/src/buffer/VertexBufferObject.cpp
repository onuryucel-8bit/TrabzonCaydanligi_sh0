#include "VertexBufferObject.h"

VertexBufferObject::~VertexBufferObject()
{
	glad_glDeleteBuffers(1, &m_id);
}

VertexBufferObject::VertexBufferObject(VertexBufferObject&& other) noexcept
{
	m_id = other.m_id;
	other.m_id = 0;
}

VertexBufferObject& VertexBufferObject::operator=(VertexBufferObject&& other) noexcept
{
	if (this != &other)
	{		
		if (m_id != 0)
		{
			glad_glDeleteBuffers(1, &m_id);
		}
		
		m_id = other.m_id;
		
		other.m_id = 0;
	}

	return *this;
}

void VertexBufferObject::genBuffer()
{
	glad_glGenBuffers(1, &m_id);
}

void VertexBufferObject::loadData(GLsizeiptr size, Vertex* data)
{
	//vbo ya ne oldugu soyle 
	glad_glBindBuffer(GL_ARRAY_BUFFER, m_id);
	//vbo ya veriyi yolla
	glad_glBufferData(GL_ARRAY_BUFFER, size, data, GL_STATIC_DRAW);
}

void VertexBufferObject::getData()
{
	//verisi cekilecek tamponu bagla
	glad_glBindBuffer(GL_ARRAY_BUFFER, m_id);
	
	//tamponun boyutunu getir
	GLint bufferSize = 0;
	glad_glGetBufferParameteriv(GL_ARRAY_BUFFER, GL_BUFFER_SIZE, &bufferSize);
	spdlog::info("Buffer size: {} bytes", bufferSize);

	//tampon isaretcisini al
	Vertex* vertices = static_cast<Vertex*>(glad_glMapBuffer(GL_ARRAY_BUFFER, GL_READ_ONLY));

	//kontrol
	if (vertices != nullptr)
	{		
		//kac tane nokta (vertex) var?
		size_t vertexCount = bufferSize / sizeof(Vertex);

		spdlog::info("Vertex count: {}", vertexCount);
		
		for (size_t i = 0; i < vertexCount; i++)
		{
			spdlog::info("x {}, y {}, z {} ", vertices[i].pos.x, vertices[i].pos.y, vertices[i].pos.z);
		}
		
		//baglantiyi birak? ne bok yiyon arka planda file.close gibi bisey galiba
		//https://registry.khronos.org/OpenGL-Refpages/gl4/html/glUnmapBuffer.xhtml
		GLboolean result = glad_glUnmapBuffer(GL_ARRAY_BUFFER);

		if (result == GL_FALSE)
		{
			spdlog::error("Tampon poh yoluna gitti galiba...");
		}
	}
}

void VertexBufferObject::unbind()
{
	//vbo baglantisini kes
	glad_glBindBuffer(GL_ARRAY_BUFFER, 0);
}
