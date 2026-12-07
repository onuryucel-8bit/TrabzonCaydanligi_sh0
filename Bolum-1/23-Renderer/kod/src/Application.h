#pragma once

#include "pch.h"
#include "Pencere/Window.h"
#include "Kamera/Camera.h"
#include "Mesh.h"
#include "Shader/Shader.h"
#include "Shader/ShaderPath.h"
#include "Isik/LightManager.h"
#include "Texture/Texture.h"
#include "Renderable.h"
#include "Renderer/Renderer.h"
#include "Renderer/Cube.h"

#include "Uniforms.h"

class Application
{
public:
	Application();

	void run();

private:
	void draw();
	void drawImgui();
	void inputs(float dt);
	void update(float dt);

	bool init();

	void updateProjection(int width, int height);

	Window* m_window;

	//Camera m_camera;
	//glm::mat4x4 m_projection;
		
	//Mesh m_object;
	//Renderable m_object;
	//Renderable m_mazgal;

	//Renderable m_cimen;
	Renderer m_renderer;

	LightManager isik;

	Texture diffuseTexture;
	Texture specTexture;

	glm::vec3 m_isikRengi = glm::vec3(1);

	Cube m_cube;

	//=====================================================//
	//=====================================================//
	//=====================================================//
	 
	//TODO dosya okuma sisteminin iyilestirilmesi gerekiyor 03.12.2026
	ImGui::FileBrowser m_fileDialog;
	int currentTexture = 0;
	int lastTexture = 0;
	const char* textureid[9] =
	{
		"dama.png",
		"tombili.jpg",
		"cizgi.png",
		"colorstone.png",
		"container.jpg",
		"graystone.png",
		"redbrick.png",
		"wall.jpg",
		"wood.png"
	};
	std::vector<std::string> modeller = 
	{ 
		"apple.obj",
		"bottle_02.obj",    
	};

	int currentItemIndex = 0;

	//=====================================================//
	//=====================================================//
	//=====================================================//

	glm::vec3 objeRengi = glm::vec3(1.0f);

	bool f_running = true;
	float FPS = 0;
	float dt = 0;

};

/*
				   ┌──────────────────────────────────────────┐
				   │                                          │
				   │  Renderer                                │
				   │                                          │
				   └──────────────────────────────────────────┘
				   ┌──────────────────────────────────────────┐
				   │                                          │
				   │  Renderable                              │
				   │                                          │
				   └──────────────────────────────────────────┘
				   ┌──────────────────────────────────────────┐
				   │  Cube                                    │
				   │                                          │
				   └──────────────────────────────────────────┘
				   ┌──────────────────┐ ┌──────────┐┌─────────┐          ┌───────────────────────┐
				   │    Mesh          │ │          ││Material │          │    LightManager       │
				   └──────────────────┘ │ Shader   │└─────────┘          └───────────────────────┘
				   ┌───┐ ┌───┐ ┌──────┐ │          │┌─────────┐          ┌─────────┐ ┌───────────┐
				   │VAO│ │VBO│ │Vertex│ │          ││ Texture │          │SpotLight│ │PointLight │
				   └───┘ └───┘ └──────┘ └──────────┘└─────────┘          └─────────┘ └───────────┘
*/