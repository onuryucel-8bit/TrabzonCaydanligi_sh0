#version 330 core

//Girdi
in vec3 normal;
in vec2 textCoord;
in vec3 fragPos;

//Cikti
out vec4 FragColor;

//uniform
//=======================//

struct Material 
{
    sampler2D m_diffuse;    
    sampler2D m_specular;

    float m_shininess;
}; 
  
uniform Material u_material;

struct PointLight
{
    vec3 m_pos;
    vec3 m_renk;

    vec3 m_ambient;
    vec3 m_diffuse;
    vec3 m_specular;
    
    float m_upConst;
    float m_constant;
    float m_linear;
    float m_quadratic;
};

#define N_POINT_LIGHTS 10

uniform PointLight u_isik[N_POINT_LIGHTS];

uniform vec3 u_cameraPos;
uniform vec3 u_objectColor;

//=======================//

vec3 CalcPointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir)
{
    int shininess = 32;

    vec3 lightDir = normalize(light.m_pos - fragPos);
    // diffuse shading
    float diff = max(dot(normal, lightDir), 0.0);
    // specular shading
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
    // attenuation
    float distance    = length(light.m_pos - fragPos);
    float attenuation = (1.0 + light.m_upConst )/ 
    (
        light.m_constant + 
        light.m_linear * distance + 
  	    light.m_quadratic * (distance * distance)
    );
    
    // combine results
    vec3 ambient  = light.m_ambient         * texture(u_material.m_diffuse, textCoord).rgb;
    vec3 diffuse  = light.m_diffuse  * diff * texture(u_material.m_diffuse, textCoord).rgb;
    vec3 specular = light.m_specular * spec * texture(u_material.m_specular, textCoord).rgb;

    ambient  *= attenuation;
    diffuse  *= attenuation;
    specular *= attenuation;

    return (ambient + diffuse + specular) * u_objectColor;
} 

void main()
{               
    vec3 N = normalize(normal);
    vec3 viewDir = normalize(u_cameraPos - fragPos);

    vec3 result = vec3(0);
    for(int i = 0; i < N_POINT_LIGHTS; i++)
    {
        result += CalcPointLight(u_isik[i], N, fragPos, viewDir);
    }
    
    FragColor = vec4(result, 1.0f);
} 
