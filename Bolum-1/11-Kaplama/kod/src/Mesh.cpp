#include "Mesh.h"

Mesh::Mesh()
{

}

Mesh::Mesh(std::vector<Vertex>& vertices)
{
    m_vertices = vertices;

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

    vbo.unbind();
    vao.unbind();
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