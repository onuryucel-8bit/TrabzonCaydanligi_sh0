#pragma once

#include "../pch.h"
#include "../Isik.h"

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

    void addAllUniform();

    const char* glTypeToString(GLenum type);
    

    //------------------------------------------------------------------//
    //------------------------------------------------------------------//     
    
    //struct Isik
    void setUniform(std::string uniformName, Isik& isik);

    //float
    void setUniform(std::string uniformName, float value);

    //Texture
    void setUniform(std::string uniformName, GLint textureUnit);

    //vec4
    void setUniform(std::string uniformName, glm::vec4 vec);

    //vec3
    void setUniform(std::string uniformName, glm::vec3 vec);

    //mat4x4
    void setUniform(std::string uniformName, glm::mat4 mat);

    //mat3x3
    void setUniform(std::string uniformName, glm::mat3 mat);
    //------------------------------------------------------------------//
    //------------------------------------------------------------------//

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
