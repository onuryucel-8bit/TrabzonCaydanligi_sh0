#pragma once

#include <glad/glad.h>

#include <iostream>
#include <string>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <unordered_map>

#include <glm/glm/glm.hpp>
#include <glm/glm/gtc/type_ptr.hpp>

namespace fs = std::filesystem;

class Shader
{
public:
    Shader();
    ~Shader();

    
    void createProgram();

    void compile(GLenum shadertype, std::string path);

    void addUniform(std::string uniformName);

    void setUniform(std::string uniformName, glm::vec4 vec);
    void setUniform(std::string uniformName, glm::vec3 vec);

    void setUniform(std::string uniformName, glm::mat4 mat);
    void setUniform(std::string uniformName, glm::mat3 mat);

    void link();

    GLuint m_programId;

#ifdef _DEBUG
    bool m_programCreated = false;
#endif // _DEBUG

    
private:

#ifdef _DEBUG
    #define DEBUG_searchUniform(uniform) searchUniform(uniform)
    bool searchUniform(std::string uniform);
#else
    #define DEBUG_init(uniform) ((void)0)

#endif // _DEBUG

    std::string readFile(fs::path path);
    std::unordered_map<std::string, GLint> m_uniforms;
};
