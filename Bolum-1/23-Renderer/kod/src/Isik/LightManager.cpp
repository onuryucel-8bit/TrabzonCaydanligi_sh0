#include "LightManager.h"

LightManager::LightManager()
{		
	
}

void LightManager::add(PointLight pointLight)
{
	//isigi ekle
	m_pointLights.push_back(pointLight);

	//isigin nerde oldugu gostermeye yarayan isik modellerini yukle
	//Renderable marker;
	//marker.init("Kure.obj", m_meshShader);
	
	//marker.m_mesh.m_scale = glm::vec3(0.05f);
	//marker.m_mesh.m_pos = pointLight.m_pos;

	//m_pointlightMarkers.emplace_back(std::move(marker));
}

void LightManager::drawMarkers(glm::mat4x4 viewMatrix, glm::mat4x4 projection)
{
	/*for (size_t i = 0; i < m_pointlightMarkers.size(); i++)
	{
		Renderable& marker = m_pointlightMarkers[i];

		glm::mat4 model(1.0f);

		model = glm::translate(model, marker.m_mesh.m_pos);
		model = glm::scale(model, marker.m_mesh.m_scale);

		glm::mat4 MVP = projection * viewMatrix * model;

		glad_glUseProgram(m_meshShader.m_programId);
		m_meshShader.setUniform(u_transform, MVP);

		marker.draw(viewMatrix, projection, GL_TRIANGLES);
	}	*/
}

void LightManager::init()
{
	
	m_meshShader.init(shaderPath::obj_vertexShader, shaderPath::obj_fragShader, "lightMarker");

	if (m_shader.f_programCreated == false)
	{
		m_shader.init(shaderPath::pointLight_vertex, shaderPath::pointLight_frag, "pointLight");
	}

	//switch (m_type)
	//{
	//
	//case LightType::Point:
	//{		
	//	if (m_shader.f_programCreated == false)
	//	{
	//		m_shader.init(shaderPath::pointLight_vertex, shaderPath::pointLight_frag, "pointLight");
	//	}		
	//}
	//	break;

	//case LightType::Spot:
	//{
	//	/*if (m_shader.f_programCreated == false)
	//	{
	//		m_shader.init(shaderPath::spotIsik_vertexShader, shaderPath::spotIsik_fragShader, "spotlight");
	//	}
	//	m_light = std::make_unique<SpotLight>();

	//	SpotLight* light = dynamic_cast<SpotLight*>(m_light.get());

	//	light->m_pos = { 1.2f, 0.5f, -1.0f };
	//	light->m_renk = { 1.0f, 1.0f, 1.0f };
	//	
	//	light->m_cutOff = 0.5f;
	//	light->m_direction = { -10.0f, -2.7f, 5.0f };
	//	light->m_pitch = 0;
	//	light->m_yav = 1.9;

	//	m_mesh.m_vertices = loadObj("kamera.obj");
	//	m_mesh.init();

	//	m_mesh.m_scale = glm::vec3(0.05f);
	//	m_mesh.m_pos = { 1.2f, 0.5f, -1.0f };*/

	//}
	//	break;
	//
	//}
}

void LightManager::update(glm::mat4x4 viewMatrix, glm::mat4x4 projection, glm::mat3x3 normalMatrix, glm::vec3 cameraPos, glm::mat4x4 object)
{	
	glm::mat4 transform = projection * viewMatrix;

	for (size_t i = 0; i < m_pointLights.size(); i++)
	{	
		//SHADER
		glad_glUseProgram(m_shader.m_programId);
		m_shader.setUniform(u_objectColor, glm::vec3(1));
		m_shader.setUniform(u_transform, transform);
		m_shader.setUniform(u_normalMatrix, normalMatrix);
		m_shader.setUniform(u_cameraPos, cameraPos);
		m_shader.setUniform(u_model, object);

		m_shader.setUniform(u_isik, m_pointLights[i], i);
	}
}