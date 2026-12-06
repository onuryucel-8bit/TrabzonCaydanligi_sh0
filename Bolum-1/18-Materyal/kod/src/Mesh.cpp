#include "Mesh.h"

Mesh::Mesh()
{
    m_rot = { 0,0,0 };
    m_pos = { 0,0,0 };
    m_scale = { 1,1,1 };
}

void Mesh::init()
{  
    vao.genBuffer();
    vbo.genBuffer();

    vao.bind();
    //boyut, adres
    vbo.loadData(sizeof(Vertex) * m_vertices.size(), m_vertices.data());

    //loc, veri miktari, dizinin uzunlugu

    //pozisyon
    vao.loadAttrib(0, 3, sizeof(Vertex), offsetof(Vertex, pos));
    //dik vektorler
    vao.loadAttrib(1, 3, sizeof(Vertex), offsetof(Vertex, normal));
    //kaplama koordinatlari
    vao.loadAttrib(2, 2, sizeof(Vertex), offsetof(Vertex, uv));

    vbo.unbind();
    vao.unbind();
}

void Mesh::updateVBO(std::vector<Vertex>& vertices)
{
    m_vertices = vertices;

    vbo.loadData(m_vertices.size() * sizeof(Vertex), m_vertices.data());
    
    vbo.unbind();
}

void Mesh::draw(Shader& shader)
{
    glad_glUseProgram(shader.m_programId);

    glad_glBindVertexArray(vao.m_id);
    glad_glDrawArrays(GL_TRIANGLES, 0, m_vertices.size());
}
