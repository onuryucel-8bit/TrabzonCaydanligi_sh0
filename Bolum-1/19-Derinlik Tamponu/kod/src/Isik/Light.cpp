#include "Light.h"

Light::Light()
{
	counter++;
	index = counter;
}

void Light::init(LightType type)
{
	m_type = type;
	
	m_meshShader.init(shaderPath::obj_vertexShader, shaderPath::obj_fragShader);

	

	switch (m_type)
	{
	/*case LightType::Directional:
	{
		m_shader.init(shaderPath::pointLight_vertex, shaderPath::pointLight_frag);
		m_light = std::make_unique<DirectionalLight>();

		DirectionalLight* light = dynamic_cast<DirectionalLight*>(m_light.get());

		light->m_pos = { 1.2f, 0.5f, -1.0f };
		light->m_renk = { 1.0f, 1.0f, 1.0f };
		
		light->m_ambient = glm::vec3(0.0f);	
		light->m_diffuse = glm::vec3(0.0f);
		light->m_specular = glm::vec3(0.0f);

		light->m_direction = { -10.0f, -2.7f, 5.0f };

		m_mesh.m_vertices = loadObj("kamera.obj");
		m_mesh.init();

		m_mesh.m_scale = glm::vec3(0.05f);
		m_mesh.m_pos = { 1.2f, 0.5f, -1.0f };
	}*/

	case LightType::Point:
	{		
		if (m_shader.f_programCreated == false)
		{
			m_shader.init(shaderPath::pointLight_vertex, shaderPath::pointLight_frag);
		}
		m_light = std::make_unique<PointLight>();

		PointLight* light = dynamic_cast<PointLight*>(m_light.get());

		light->m_pos = { 1.2f, 0.5f, -1.0f };
		light->m_renk = { 1.0f, 1.0f, 1.0f };
		
		
		m_mesh.m_vertices = loadObj("Kure.obj");
		m_mesh.init();

		m_mesh.m_scale = glm::vec3(0.05f);
		m_mesh.m_pos = { 1.2f, 0.5f, -1.0f };
	}
		break;

	case LightType::Spot:
	{
		if (m_shader.f_programCreated == false)
		{
			m_shader.init(shaderPath::spotIsik_vertexShader, shaderPath::spotIsik_fragShader);
		}
		m_light = std::make_unique<SpotLight>();

		SpotLight* light = dynamic_cast<SpotLight*>(m_light.get());

		light->m_pos = { 1.2f, 0.5f, -1.0f };
		light->m_renk = { 1.0f, 1.0f, 1.0f };
		
		light->m_cutOff = 0.5f;
		light->m_direction = { -10.0f, -2.7f, 5.0f };
		light->m_pitch = 0;
		light->m_yav = 1.9;

		m_mesh.m_vertices = loadObj("kamera.obj");
		m_mesh.init();

		m_mesh.m_scale = glm::vec3(0.05f);
		m_mesh.m_pos = { 1.2f, 0.5f, -1.0f };

	}
		break;
	
	}
}

void Light::update(glm::mat4x4 viewMatrix, glm::mat4x4 projection)
{
	//====================================================================================//
	//====================================================================================//
	//====================================================================================//
	glm::vec3 target(0.0f, 0.0f, -1.0f);

	m_mesh.m_pos = m_light.get()->m_pos;

	//tasima
	glm::mat4x4 model = glm::translate(glm::mat4x4(1.0f), m_mesh.m_pos);

	//dondurme
	model = glm::rotate(model, glm::radians(m_mesh.m_rot.z), glm::vec3(0, 0, 1));
	model = glm::rotate(model, glm::radians(m_mesh.m_rot.y), glm::vec3(0, 1, 0));
	model = glm::rotate(model, glm::radians(m_mesh.m_rot.x), glm::vec3(1, 0, 0));

	if (m_type != LightType::Point)
	{
		glm::mat4x4 spotRot_yaw = glm::rotate(model, *getYav(), glm::vec3(0.0f, 1.0f, 0.0f));
		glm::mat4x4 spotRot_pitch = glm::rotate(spotRot_yaw, *getPitch(), glm::vec3(1.0f, 0.0f, 0.0f));

		setDirection(glm::normalize(glm::vec3(spotRot_pitch * glm::vec4(target, 0.0f))));

		//olcekleme
		model = glm::scale(spotRot_pitch, m_mesh.m_scale);
	}

	model = glm::scale(model, m_mesh.m_scale);
	//------------------------------------------//

	glm::mat4x4 transform = projection * viewMatrix * model;

	glad_glUseProgram(m_meshShader.m_programId);	
	m_meshShader.setUniform(u_transform, transform);

	

	//====================================================================================//
	//====================================================================================//
	//====================================================================================//
	glad_glUseProgram(m_shader.m_programId);

	switch (m_type)
	{
	/*case LightType::Directional:
		m_shader.setUniform(u_isik, *dynamic_cast<DirectionalLight*>(m_light.get()));
		break;*/

	case LightType::Point:
		m_shader.setUniform(u_isik, *dynamic_cast<PointLight*>(m_light.get()), index);
		break;

	case LightType::Spot:		
		m_shader.setUniform(u_isik, *dynamic_cast<SpotLight*>(m_light.get()));
		break;
	}
}

void Light::draw()
{
	m_mesh.draw(m_meshShader);
}

void Light::setColor(glm::vec3 lightColor)
{
	m_light.get()->m_renk = lightColor;
}

void Light::setPosition(glm::vec3 position)
{
	m_light.get()->m_pos = position;
	m_mesh.m_pos = position;
}

void Light::setYav(float value)
{
	if (m_type == LightType::Spot)
	{
		dynamic_cast<SpotLight*>(m_light.get())->m_yav = value;
	}
}

void Light::setPitch(float value)
{
	if (m_type == LightType::Spot)
	{
		SpotLight* light = dynamic_cast<SpotLight*>(m_light.get());
		light->m_pitch = value;
	}
}

glm::vec3& Light::getDirection()
{
	if (m_type == LightType::Spot)
	{
		SpotLight* light = dynamic_cast<SpotLight*>(m_light.get());
		return light->m_direction;
	}

	throw std::logic_error(
		std::format("HATA::ISIK:: Bu isik tipinde Direction yok! {}", __FUNCTION__)
	);
}

glm::vec3& Light::getPosition()
{
	return m_light.get()->m_pos;
}

float* Light::getYav()
{
	if (m_type == LightType::Spot)
	{
		SpotLight* light = dynamic_cast<SpotLight*>(m_light.get());
		return &light->m_yav;			
	}

	return nullptr;	
}

float* Light::getPitch()
{
	if (m_type == LightType::Spot)
	{
		SpotLight* light = dynamic_cast<SpotLight*>(m_light.get());
		return &light->m_pitch;
	}

	return nullptr;
}

void Light::setDirection(glm::vec3 direction)
{
	//TODO yone sahip olan su zamazingo isik icin ekleme yap
	if (m_type == LightType::Spot) //|| m_type == LightType::Directional)
	{
		SpotLight* light = dynamic_cast<SpotLight*>(m_light.get());
		light->m_direction = direction;
	}
}



glm::vec3& Light::getAmbient()
{	
	return m_light.get()->m_ambient;	
}

glm::vec3& Light::getDiffuse()
{
	return m_light.get()->m_diffuse;
}

glm::vec3& Light::getSpec()
{
	return m_light.get()->m_specular;
}


float& Light::getUpConstant()
{
	switch (m_type)
	{
	case LightType::Point:
	{
		PointLight* light = dynamic_cast<PointLight*>(m_light.get());
		return light->m_upConst;
	}
	case LightType::Spot:
	{
		//SpotLight* light = dynamic_cast<SpotLight*>(m_light.get());
		//return light->m_quadratic;
	}
	}//switch end

	throw std::logic_error(
		std::format("HATA::ISIK:: Bu isik tipinde UpConstant yok! {}", __FUNCTION__)
	);
}

float& Light::getConstant()
{
	switch (m_type)
	{
		case LightType::Point:
		{
			PointLight* light = dynamic_cast<PointLight*>(m_light.get());
			return light->m_constant;
		}
		case LightType::Spot:
		{
			SpotLight* light = dynamic_cast<SpotLight*>(m_light.get());
			return light->m_constant;
		}
	}//switch end

	throw std::logic_error(
		std::format("HATA::ISIK:: Bu isik tipinde CONSTANT yok! {}", __FUNCTION__)
	);
}

float& Light::getLinear()
{
	switch (m_type)
	{
		case LightType::Point:
		{
			PointLight* light = dynamic_cast<PointLight*>(m_light.get());
			return light->m_linear;
		}
		case LightType::Spot:
		{
			SpotLight* light = dynamic_cast<SpotLight*>(m_light.get());
			return light->m_linear;
		}
	}//switch end

	throw std::logic_error(
		std::format("HATA::ISIK:: Bu isik tipinde Linear yok! {}", __FUNCTION__)
	);
}

float& Light::getQuadratic()
{
	switch (m_type)
	{
		case LightType::Point:
		{
			PointLight* light = dynamic_cast<PointLight*>(m_light.get());
			return light->m_quadratic;
		}
		case LightType::Spot:
		{
			SpotLight* light = dynamic_cast<SpotLight*>(m_light.get());
			return light->m_quadratic;
		}
	}//switch end

	throw std::logic_error(
		std::format("HATA::ISIK:: Bu isik tipinde Quadratic yok! {}", __FUNCTION__)
	);
}

float* Light::getCutOff()
{
	if (m_type == LightType::Spot)
	{
		SpotLight* light = dynamic_cast<SpotLight*>(m_light.get());
		return &light->m_cutOff;
	}
	
	return nullptr;
}

float* Light::getOuterCutOff()
{
	if (m_type == LightType::Spot)
	{
		SpotLight* light = dynamic_cast<SpotLight*>(m_light.get());
		return &light->m_outerCutOff;
	}
	
	return nullptr;
}
