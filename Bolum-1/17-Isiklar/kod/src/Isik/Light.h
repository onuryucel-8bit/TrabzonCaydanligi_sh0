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
#include "../Mesh.h"
#endif // cmake_LIGHT_USE_DEBUG_MESH

class Light
{

public:
    Light();
    inline static Shader m_shader;    
    std::unique_ptr<LightBase> m_light;

#ifdef cmake_LIGHT_USE_DEBUG_MESH
    Mesh m_mesh;
    Shader m_meshShader;
#endif

    inline static int counter = -1;
    int index = -1;

    void init(LightType type);
    void draw();

    //shader.setUniform(...); cagirir
    void update(glm::mat4x4 viewMatrix, glm::mat4x4 projection);

    void setColor(glm::vec3 lightColor);
    void setPosition(glm::vec3 position);
    void setDirection(glm::vec3 direction);
    
    void setSpecularStrength(float value);
    void setSpecPow(float value);
    void setConstant(float value);
    void setLinear(float value);
    void setQuadratic(float value);
    void setCutOff(float value);
    void setOuterCutOff(float value);
    void setYav(float value);
    void setPitch(float value);

    glm::vec3& getDirection();
    glm::vec3& getPosition();

    
    glm::vec3& getAmbient();
    glm::vec3& getDiffuse();
    glm::vec3& getSpec();

    float& getUpConstant();
    float& getConstant();
    float& getLinear();
    float& getQuadratic();

    //spot
    float* getYav();
    float* getPitch();
    float* getCutOff();
    float* getOuterCutOff();

   

private:
    LightType m_type;
};