#include "Cube.h"

Cube::Cube()
{
	//TODO initi kurucuya al
	m_shader = new Shader();
	m_shader->init(shaderPath::obj_vertexShader, shaderPath::obj_fragShader, "cube");

	m_mesh.loadMesh(loadObj(std::string(objPath::kupKaplama_standart1x1)));	
}

Cube::~Cube()
{
}

void Cube::draw(glm::mat4x4 view, glm::mat4x4& projection)
{
	//spdlog::info("CIZZ ALLAH ASKINA CIZZ ULAN");
	//projeksiyon matrisini yollamayi unutmusum 0_0

	glad_glUseProgram(m_shader->m_programId);
	
	m_shader->setUniform(u_transform, projection * view * getModelMatrix());

	
	switch (m_materialType)
	{
	case MaterialType::None:
		m_shader->setUniform(u_color, m_color);
		break;

	case MaterialType::Textured:
		if (m_material != nullptr)
		{
			m_shader->setUniform(u_texture, 0);
			m_material->m_diffuse.bind(0);
		}
		break;

	case MaterialType::Light:
		if (m_material != nullptr)
		{
			m_shader->setUniform("u_material.m_diffuse", 0);
			m_material->m_diffuse.bind(0);

			m_shader->setUniform("u_material.m_specular", 1);
			m_material->m_specular.bind(1);
		}
		break;
	}
	     
	
	glad_glBindVertexArray(m_mesh.vao.m_id);
		
	RenderState::m_drawCalls++;
	RenderState::m_triangle += m_mesh.m_count / 3;
		
	glad_glDrawArrays(GL_TRIANGLES, 0, m_mesh.m_count);
}

glm::vec3& Cube::setPosition()
{
	return m_mesh.m_pos;
}

glm::vec3& Cube::setScale()
{
	return m_mesh.m_scale;
}

glm::vec3& Cube::setRot()
{
	return m_mesh.m_rot;
}
