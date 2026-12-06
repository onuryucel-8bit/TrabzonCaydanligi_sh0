#include "VertexArrayObject.h"

VertexArrayObject::~VertexArrayObject()
{
    glad_glDeleteVertexArrays(1, &m_id);
}

void VertexArrayObject::genBuffer()
{
	glad_glGenVertexArrays(1, &m_id);
}

VertexArrayObject::VertexArrayObject(VertexArrayObject&& other) noexcept
{
    m_id = other.m_id;
    other.m_id = 0;
}

VertexArrayObject& VertexArrayObject::operator=(VertexArrayObject&& other) noexcept
{
    if (this != &other)
    {
       
        if (m_id != 0)
        {
            glad_glDeleteVertexArrays(1, &m_id);
        }
        
        m_id = other.m_id;
        other.m_id = 0;
    }

    return *this;
}

void VertexArrayObject::loadAttrib(GLuint index, GLint size, GLsizei stride, size_t offset)
{
    //nokta verisinin bellekte nasil tutuldugunu bildir
    //3 * sizeof(float)
    glad_glVertexAttribPointer(index, size, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(offset));
    //vertex attrib sifiri aktif hale getir

    //vertexShader icindeki location = 0 konumuna x,y,z pozisyon bilgileri buray gidicek diyoruz 
    //layout (location = 0) in vec3 aPos;
    glad_glEnableVertexAttribArray(index);
}

void VertexArrayObject::unbind()
{
    //vao baglantisini kes
    glad_glBindVertexArray(0);
}

void VertexArrayObject::bind()
{
	//vao => vbo bagla
	glad_glBindVertexArray(m_id);
}
