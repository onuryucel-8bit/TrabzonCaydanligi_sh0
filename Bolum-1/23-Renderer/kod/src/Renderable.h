#pragma once

#include "pch.h"

#include "Mesh.h"
#include "Shader/Shader.h"
#include "Shader/ShaderPath.h"
#include "ObjLoader.h"
#include "Uniforms.h"
#include "Material.h"

class Renderable
{
public:
	Renderable();
	~Renderable();

	Renderable(const Renderable&) = delete;	
	Renderable& operator=(const Renderable&) = delete;
	
	Renderable(Renderable&& other) noexcept;
	Renderable& operator=(Renderable&& other) noexcept;

	glm::mat4x4 getModelMatrix();

	//materyal yok
	void init(std::string model, Shader& shader);

	//shader disardan geliyorsa
	void init(std::string model, std::string diffuse, std::string spec, Shader& shader);

	//Sadece kaplama yukleniyorsa isik etkilemez
	void init(fs::path vertex, fs::path fragment, std::string texture, std::vector<Vertex>& vertices);

	void init(fs::path vertex, fs::path fragment, std::string model);
	void init(fs::path vertex, fs::path fragment, std::vector<Vertex>& vertices);
	void init(fs::path vertex, fs::path fragment, std::string model, std::string diffuse, std::string spec);

	virtual void draw(glm::mat4x4 view, glm::mat4x4& projection) = 0;

protected:
	Mesh m_mesh;
	Shader* m_shader = nullptr;
	Material* m_material = nullptr;
	MaterialType m_materialType = MaterialType::None;

private:

};

