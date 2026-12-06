#include "Mesh.h"

Mesh::Mesh()
{
    m_rot = { 0,0,0 };
    m_pos = { 0,0,0 };
    m_scale = { 1,1,1 };
}

Mesh::Mesh(Mesh&& other) noexcept
    : 
    //m_vertices(std::move(other.m_vertices)),
    vao(std::move(other.vao)),
    vbo(std::move(other.vbo)),
    m_rot(other.m_rot),
    m_pos(other.m_pos),
    m_scale(other.m_scale),
    m_count(other.m_count)
{
}

Mesh& Mesh::operator=(Mesh&& other) noexcept
{
    if (this != &other)
    {
        //m_vertices = std::move(other.m_vertices);

        vao = std::move(other.vao);
        vbo = std::move(other.vbo);

        m_rot = other.m_rot;
        m_pos = other.m_pos;
        m_scale = other.m_scale;

        m_count = other.m_count;
    }

    return *this;
}

void Mesh::loadMesh(std::vector<Vertex>&& vertices)
{

    m_count = vertices.size();

    vao.genBuffer();
    vbo.genBuffer();

    vao.bind();
    //boyut, adres
    vbo.loadData(sizeof(Vertex) * vertices.size(), vertices.data());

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
    //m_vertices = vertices;

    m_count = vertices.size();

    vbo.loadData(vertices.size() * sizeof(Vertex), vertices.data());
    
    vbo.unbind();
}

void Mesh::draw(Shader& shader, GLenum mode)
{
    
    /*glad_glUseProgram(shader.m_programId);

    glad_glBindVertexArray(vao.m_id);

    if (mode == GL_TRIANGLES)
    {
        RenderState::m_drawCalls++;
        RenderState::m_triangle += m_count / 3;
    }

    glad_glDrawArrays(mode, 0, m_count);*/
}
