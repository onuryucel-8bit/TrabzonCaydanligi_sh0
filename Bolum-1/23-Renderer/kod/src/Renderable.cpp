#include "Renderable.h"

Renderable::Renderable()
{
}

Renderable::~Renderable()
{
}

Renderable::Renderable(Renderable&& other) noexcept
    :
    m_mesh(std::move(other.m_mesh)),
    m_shader(std::move(other.m_shader)),
    m_material(other.m_material)
    
{
}

Renderable& Renderable::operator=(Renderable&& other) noexcept
{
    if (this != &other)
    {
        m_mesh = std::move(other.m_mesh);
        m_shader = std::move(other.m_shader);

        m_material = other.m_material;
        other.m_material = nullptr;
    }

    return *this;
}

glm::mat4x4 Renderable::getModelMatrix()
{
    //------------------------------------------//
    //T * Rz * Ry * Rx * S

    //tasima
    glm::mat4x4 model = glm::translate(glm::mat4x4(1.0f), m_mesh.m_pos);

    //dondurme
    model = glm::rotate(model, glm::radians(m_mesh.m_rot.z), glm::vec3(0, 0, 1));
    model = glm::rotate(model, glm::radians(m_mesh.m_rot.y), glm::vec3(0, 1, 0));
    model = glm::rotate(model, glm::radians(m_mesh.m_rot.x), glm::vec3(1, 0, 0));

    //olcekleme
    return glm::scale(model, m_mesh.m_scale);
    //------------------------------------------//
}

void Renderable::init(std::string model, Shader& shader)
{
    m_mesh.loadMesh(loadObj(model));

    m_shader = &shader;
}

void Renderable::init(std::string model, std::string diffuse, std::string spec, Shader& shader)
{
    m_mesh.loadMesh(loadObj(std::string(objPath::kupKaplama_standart1x1)));
    
    m_shader = &shader;

    m_material = new Material();
    m_material->m_type = MaterialType::Light;

    //TODO surayi duzelt, id kurucuda olustursun
    m_material->m_diffuse.generate();
    m_material->m_diffuse.loadTexture(diffuse);

    m_material->m_specular.generate();
    m_material->m_specular.loadTexture(spec);
}

void Renderable::init(fs::path vertex, fs::path fragment, std::string texture, std::vector<Vertex>& vertices)
{
    m_shader = new Shader();

    //shader olustur ve derle
    m_shader->init(vertex, fragment, "renderable_textured");

    //veriyi yukle
    m_mesh.loadMesh(std::move(vertices));

    //material olustur
    m_material = new Material();
    m_material->m_type = MaterialType::Textured;

    //kaplamayi olustur ve yukle
    m_material->m_diffuse.generate();
    m_material->m_diffuse.loadTexture(texture);

}

void Renderable::init(fs::path vertex, fs::path fragment, std::string model)
{
    m_shader = new Shader();

    m_shader->init(vertex, fragment, "renderable");

    m_mesh.loadMesh(loadObj(std::string(objPath::kupKaplama_standart1x1)));

}

void Renderable::init(fs::path vertex, fs::path fragment, std::vector<Vertex>& vertices)
{
    m_shader = new Shader();

    m_shader->init(vertex, fragment, "renderable");

    m_mesh.loadMesh(std::move(vertices));    
}

void Renderable::init(fs::path vertex, fs::path fragment, std::string model, std::string diffuse, std::string spec)
{
    m_shader = new Shader();

    m_shader->init(vertex, fragment, "renderable");

    m_mesh.loadMesh(loadObj(std::string(objPath::kupKaplama_standart1x1)));    

    m_material = new Material();

    //TODO surayi duzelt, id kurucuda olustursun
    m_material->m_diffuse.generate();
    m_material->m_diffuse.loadTexture(diffuse);

    m_material->m_specular.generate();
    m_material->m_specular.loadTexture(spec);
}

void Renderable::draw(glm::mat4x4& view, glm::mat4x4& projection, GLenum drawMode)
{
    glad_glUseProgram(m_shader->m_programId);

    if (m_material != nullptr)
    {
        switch (m_material->m_type)
        {
        case MaterialType::None:
            break;

        case MaterialType::Textured:
            m_shader->setUniform(u_texture, 0);
            m_material->m_diffuse.bind(0);
            break;

        case MaterialType::Light:                        
            m_shader->setUniform("u_material.m_diffuse", 0);
            m_material->m_diffuse.bind(0);
            
            m_shader->setUniform("u_material.m_specular", 1);
            m_material->m_specular.bind(1);           
            break;
        }
    }        

    glad_glBindVertexArray(m_mesh.vao.m_id);

    if (drawMode == GL_TRIANGLES)
    {
        RenderState::m_drawCalls++;
        RenderState::m_triangle += m_mesh.m_count / 3;
    }

    glad_glDrawArrays(drawMode, 0, m_mesh.m_count);    
}