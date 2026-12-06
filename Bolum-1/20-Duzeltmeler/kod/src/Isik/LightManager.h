#pragma once

#include <format>
#include <glm/glm/glm.hpp>
#include <glm/glm/gtc/matrix_transform.hpp>

#include "../Shader/Shader.h"
#include "../Shader/ShaderPath.h"
#include "BaseLight.h"
#include "../Uniforms.h"
#include "../ObjLoader.h"

#ifdef cmake_LIGHT_USE_DEBUG_MESH
//#include "../Mesh.h"
#include "../Renderable.h"
#endif // cmake_LIGHT_USE_DEBUG_MESH

class LightManager
{

public:
    LightManager();
    Shader m_shader;    

    

    void init();
    void add(PointLight pointLight);
    void drawMarkers(glm::mat4x4 viewMatrix, glm::mat4x4 projection);

    //shader.setUniform(...); cagirir
    void update(glm::mat4x4 viewMatrix, glm::mat4x4 projection, glm::mat3x3 normalMatrix, glm::vec3 cameraPos, glm::mat4x4 object);

#ifdef cmake_LIGHT_USE_DEBUG_MESH
    Shader m_meshShader;
#endif
   
    std::vector<PointLight> m_pointLights;
    std::vector<Renderable> m_pointlightMarkers;
       
private:

};