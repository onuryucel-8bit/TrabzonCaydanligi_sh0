#pragma once

#include "../pch.h"

namespace fs = std::filesystem;

class Shader
{
public:
    Shader();

    //program olusturur
    //verilen vertex, fragment dosyalari derleyip baglar
    Shader(fs::path vertex, fs::path fragment);
    ~Shader();

    
    void createProgram();

    void compile(GLenum shadertype, std::string path, bool icCagrim = false);

    void addUniform(std::string uniformName);

    //Texture
    void setUniform(std::string uniformName, GLint textureUnit);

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
