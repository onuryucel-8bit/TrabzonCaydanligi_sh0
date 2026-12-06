#include "Shader.h"

Shader::Shader()
{
   
}

Shader::Shader(fs::path vertex, fs::path fragment)
{
    createProgram();

    vertex = "shaders/" + vertex.string();
    fragment = "shaders/" + fragment.string();

    std::string vertexSource = cmake_PROJECT_RES + vertex.string();
    std::string fragmentSource = cmake_PROJECT_RES + fragment.string();

    if (fs::exists(vertexSource))
    {
        compile(GL_VERTEX_SHADER, vertexSource, true);
    }
    else
    {
        spdlog::error("VertexShader dosyasi yok veya yol yanlis {}", vertexSource);
    }

    if (fs::exists(fragmentSource))
    {
        compile(GL_FRAGMENT_SHADER, fragmentSource, true);
    }
    else
    {
        spdlog::error("FragmentShader dosyasi yok veya yol yanlis {}", fragmentSource);
    }

    link();

    addAllUniform();
}

Shader::~Shader()
{
}

void Shader::init(fs::path vertex, fs::path fragment, std::string name)
{
    m_name = name;

    createProgram();

    vertex = "shaders/" + vertex.string();
    fragment = "shaders/" + fragment.string();

    std::string vertexSource = cmake_PROJECT_RES + vertex.string();
    std::string fragmentSource = cmake_PROJECT_RES + fragment.string();

    if (fs::exists(vertexSource))
    {
        compile(GL_VERTEX_SHADER, vertexSource, true);
    }
    else
    {
        spdlog::error("VertexShader dosyasi yok veya yol yanlis {}", vertexSource);
    }

    if (fs::exists(fragmentSource))
    {
        compile(GL_FRAGMENT_SHADER, fragmentSource, true);
    }
    else
    {
        spdlog::error("FragmentShader dosyasi yok veya yol yanlis {}", fragmentSource);
    }

    link();

    addAllUniform();
}

void Shader::load(fs::path vertex, fs::path fragment)
{
    createProgram();

    vertex = "shaders/" + vertex.string();
    fragment = "shaders/" + fragment.string();

    std::string vertexSource = cmake_PROJECT_RES + vertex.string();
    std::string fragmentSource = cmake_PROJECT_RES + fragment.string();

    if (fs::exists(vertexSource))
    {
        compile(GL_VERTEX_SHADER, vertexSource, true);
    }
    else
    {
        spdlog::error("VertexShader dosyasi yok veya yol yanlis {}", vertexSource);
    }

    if (fs::exists(fragmentSource))
    {
        compile(GL_FRAGMENT_SHADER, fragmentSource, true);
    }
    else
    {
        spdlog::error("FragmentShader dosyasi yok veya yol yanlis {}", fragmentSource);
    }

    link();

    addAllUniform();
}

void Shader::createProgram()
{
    m_programId = glad_glCreateProgram();

    f_programCreated = true;
}

void Shader::compile(GLenum shadertype, std::string path, bool icCagrim)
{
#ifdef _DEBUG
    if (!f_programCreated)
    {
        spdlog::error("alooo program olusturma fonksiyonunu cagirmadin");
    }
#endif

    //shader olustur
    GLuint shaderid;
    shaderid = glad_glCreateShader(shadertype);

    std::string source;
    //dosyayi oku
    if (icCagrim == false)
    {
        path = "shaders/" + path;
        source = cmake_PROJECT_RES + path;
    }    
    else
    {
        source = path;
    }

    std::string shaderSource = readFile(source);
    const char* sourceCStr = shaderSource.c_str();

    //derle
    glad_glShaderSource(shaderid, 1, &sourceCStr, NULL);
    glad_glCompileShader(shaderid);

    //hata varsa yazdir
    int  success;
    char infoLog[512];
    glad_glGetShaderiv(shaderid, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        glad_glGetShaderInfoLog(shaderid, 512, NULL, infoLog);
        switch (shadertype)
        {
        case GL_VERTEX_SHADER:
            std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << "\n";
            break;

        case GL_FRAGMENT_SHADER:
            std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << "\n";
            break;
        }
    }

    glad_glAttachShader(m_programId, shaderid);

    glad_glDeleteShader(shaderid);

}

void Shader::addUniform(std::string uniformName)
{
    int uniformLocation = glad_glGetUniformLocation(m_programId, uniformName.c_str());
    if (uniformLocation != -1)
    {
        m_uniforms[uniformName] = uniformLocation;
    }
    else
    {
        std::cout << "HATA:: uniform eklerken hata olustu isim yanlis veya uniform tanimsiz[" << uniformName << "]\n";
    }
}

//https://stackoverflow.com/questions/440144/in-opengl-is-there-a-way-to-get-a-list-of-all-uniforms-attribs-used-by-a-shade
//TODO glGetProgramInterfaceiv fonksiyonuna cevrim yap
void Shader::addAllUniform()
{
    //spdlog::debug("{}", __FUNCTION__);

    GLint activeUniforms;
    GLsizei length; // name length
    GLint size; // size of the variable
    GLenum type; // type of the variable (float, vec3 or mat4, etc)
    
    glad_glGetProgramiv(m_programId, GL_ACTIVE_UNIFORMS, &activeUniforms);

#ifdef DEBUG_SHADER_ACTIVE_UNIFORM_NAMES
    spdlog::debug("Active Uniforms: {}", activeUniforms);
#endif // DEBUG_SHADER_ACTIVE_UNIFORM_NAMES


    //en uzun uniform un uzunlugunu al
    GLint maxNameLength;
    glad_glGetProgramiv(m_programId, GL_ACTIVE_UNIFORM_MAX_LENGTH, &maxNameLength);

    std::vector<GLchar> uniformName(maxNameLength);

    for (int i = 0; i < activeUniforms; i++)
    {        
        glad_glGetActiveUniform(m_programId, (GLuint)i, maxNameLength, &length, &size, &type, uniformName.data());

        std::string name(uniformName.data(), length);

#ifdef DEBUG_SHADER_ACTIVE_UNIFORM_NAMES
        spdlog::debug("Uniform {} Type: {} Name: {}", i, glTypeToString(type), name);
#endif // DEBUG_SHADER_ACTIVE_UNIFORM_NAMES

        addUniform(name);
    }
}

const char* Shader::glTypeToString(GLenum type)
{    
    switch (type)
    {
    case GL_FLOAT:          return "float";
    case GL_FLOAT_VEC2:     return "vec2";
    case GL_FLOAT_VEC3:     return "vec3";
    case GL_FLOAT_VEC4:     return "vec4";

    case GL_INT:            return "int";
    case GL_INT_VEC2:       return "ivec2";
    case GL_INT_VEC3:       return "ivec3";
    case GL_INT_VEC4:       return "ivec4";

    case GL_BOOL:           return "bool";

    case GL_FLOAT_MAT2:     return "mat2";
    case GL_FLOAT_MAT3:     return "mat3";
    case GL_FLOAT_MAT4:     return "mat4";

    case GL_SAMPLER_2D:     return "sampler2D";
    case GL_SAMPLER_CUBE:   return "samplerCube";

    default:                return "Doktor BU NE?";
    }    
}

void Shader::setUniform(std::string uniformName, PointLight& isik, int index)
{    
    if (index != -1)
    {
        std::string indexB = "[" + std::to_string(index) + "]";

        DEBUG_searchUniform(uniformName + indexB + ".m_pos");
        DEBUG_searchUniform(uniformName + indexB + ".m_renk");
        DEBUG_searchUniform(uniformName + indexB + ".m_ambient");
        DEBUG_searchUniform(uniformName + indexB + ".m_diffuse");
        DEBUG_searchUniform(uniformName + indexB + ".m_specular");
        DEBUG_searchUniform(uniformName + indexB + ".m_constant");
        DEBUG_searchUniform(uniformName + indexB + ".m_upConst");
        DEBUG_searchUniform(uniformName + indexB + ".m_linear");
        DEBUG_searchUniform(uniformName + indexB + ".m_quadratic");

        setUniform(uniformName + indexB + ".m_pos", isik.m_pos);
        setUniform(uniformName + indexB + ".m_renk", isik.m_renk);


        setUniform(uniformName + indexB + ".m_ambient", isik.m_ambient);
        setUniform(uniformName + indexB + ".m_diffuse", isik.m_diffuse);
        setUniform(uniformName + indexB + ".m_specular", isik.m_specular);

        setUniform(uniformName + indexB + ".m_upConst", isik.m_upConst);
        setUniform(uniformName + indexB + ".m_constant", isik.m_constant);
        setUniform(uniformName + indexB + ".m_linear", isik.m_linear);
        setUniform(uniformName + indexB + ".m_quadratic", isik.m_quadratic);
    }
    else
    {
        DEBUG_searchUniform(uniformName + ".m_pos");
        DEBUG_searchUniform(uniformName + ".m_renk");


        DEBUG_searchUniform(uniformName + ".m_ambient");
        DEBUG_searchUniform(uniformName + ".m_diffuse");
        DEBUG_searchUniform(uniformName + ".m_specular");

        DEBUG_searchUniform(uniformName + ".m_constant");
        DEBUG_searchUniform(uniformName + ".m_linear");
        DEBUG_searchUniform(uniformName + ".m_quadratic");

        setUniform(uniformName + ".m_pos", isik.m_pos);
        setUniform(uniformName + ".m_renk", isik.m_renk);

        setUniform(uniformName + ".m_ambient", isik.m_ambient);
        setUniform(uniformName + ".m_diffuse", isik.m_diffuse);
        setUniform(uniformName + ".m_specular", isik.m_specular);

        setUniform(uniformName + ".m_constant", isik.m_constant);
        setUniform(uniformName + ".m_linear", isik.m_linear);
        setUniform(uniformName + ".m_quadratic", isik.m_quadratic);
    }
}

void Shader::setUniform(std::string uniformName, SpotLight& isik)
{
    DEBUG_searchUniform(uniformName + ".m_pos");
    DEBUG_searchUniform(uniformName + ".m_renk");
    DEBUG_searchUniform(uniformName + ".m_direction");
    DEBUG_searchUniform(uniformName + ".m_ambient");
    

    DEBUG_searchUniform(uniformName + ".m_constant");
    DEBUG_searchUniform(uniformName + ".m_linear");
    DEBUG_searchUniform(uniformName + ".m_quadratic");
    DEBUG_searchUniform(uniformName + ".m_cutOff");
    DEBUG_searchUniform(uniformName + ".m_outerCutOff");

    setUniform(uniformName + ".m_pos", isik.m_pos);
    setUniform(uniformName + ".m_renk", isik.m_renk);
    setUniform(uniformName + ".m_direction", isik.m_direction);

    setUniform(uniformName + ".m_ambient", isik.m_ambient);    
    //setUniform(uniformName + ".m_specularStrength", isik.m_specularStrength);
    //setUniform(uniformName + ".m_specPow", isik.m_specPow);
    
    setUniform(uniformName + ".m_constant", isik.m_constant);
    setUniform(uniformName + ".m_linear", isik.m_linear);
    setUniform(uniformName + ".m_quadratic", isik.m_quadratic);

    setUniform(uniformName + ".m_cutOff", isik.m_cutOff);
    setUniform(uniformName + ".m_outerCutOff", isik.m_outerCutOff);

}

void Shader::setUniform(std::string uniformName, float value)
{
    DEBUG_searchUniform(uniformName);
    glad_glUniform1f(m_uniforms[uniformName], value);
}

void Shader::setUniform(std::string uniformName, GLint textureUnit)
{
    DEBUG_searchUniform(uniformName);
    glad_glUniform1i(m_uniforms[uniformName], textureUnit);
}

void Shader::setUniform(std::string uniformName, glm::vec3 vec)
{
    DEBUG_searchUniform(uniformName);
    glad_glUniform3f(m_uniforms[uniformName], vec.x, vec.y, vec.z);
}

void Shader::setUniform(std::string uniformName, glm::vec4 vec)
{
    DEBUG_searchUniform(uniformName);
    glad_glUniform4f(m_uniforms[uniformName], vec.x, vec.y, vec.z, vec.w);
}

void Shader::setUniform(std::string uniformName, glm::mat3 mat)
{
    DEBUG_searchUniform(uniformName);
    glad_glUniformMatrix3fv(m_uniforms[uniformName], 1, GL_FALSE, glm::value_ptr(mat));
}

void Shader::setUniform(std::string uniformName, glm::mat4 mat)
{
    DEBUG_searchUniform(uniformName);
    glad_glUniformMatrix4fv(m_uniforms[uniformName], 1, GL_FALSE, glm::value_ptr(mat));
}

void Shader::link()
{
#ifdef _DEBUG
    if (!f_programCreated)
    {
        spdlog::error("alooo program olusturma fonksiyonunu cagirmadin");
    }
#endif

    glad_glLinkProgram(m_programId);
    int isLinked;
    char log[512];
    glad_glGetShaderiv(m_programId, GL_LINK_STATUS, &isLinked);

    if (!isLinked)
    {
        glad_glGetProgramInfoLog(m_programId, 512, 0, log);

        std::cout << "Program Linking Error:\n" << log << "\n";
    }
}

#ifdef _DEBUG

bool Shader::searchUniform(std::string uniform)
{
    auto it = m_uniforms.find(uniform);

    if (it != m_uniforms.end())
    {
        return true;
    }

    spdlog::error("Eklememissin veya boyle bir degisken YOHH! [{}]", uniform);

    return false;
}
#endif // _DEBUG

std::string Shader::readFile(fs::path path)
{
    std::fstream file(path);

    if (!file.is_open())
    {
        std::cout << "ERROR:: couldnt open the file\n";
        return "";
    }

    std::stringstream ss;

    ss << file.rdbuf();

    return ss.str();
}
