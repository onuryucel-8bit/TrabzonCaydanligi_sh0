#version 330 core

//Girdi
in vec3 normal;
in vec2 textCoord;
in vec3 fragPos;

//Cikti
out vec4 FragColor;

//uniform
//=======================//

struct Isik
{
    vec3 m_pos;
    vec3 m_renk;

    float m_ambient;
    float m_specularStrength;
    float m_specPow;

    float m_constant;
    float m_linear;
    float m_quadratic;
};

uniform Isik u_isik;

uniform sampler2D u_texture;
uniform vec3 u_cameraPos;
uniform vec3 u_objectColor;

//=======================//

void main()
{               
    vec3 ambient = u_isik.m_ambient * u_isik.m_renk;

    //isik yonunu birim hale getir    
    vec3 L = normalize(u_isik.m_pos - fragPos);
    //yuzey dik vektoru
    vec3 N = normalize(normal);

    //uzakligi hesapla
    float uzaklik = length(u_isik.m_pos - fragPos);

    //1 / d * linear + c + q * d^2
    float isikZayiflamasi = 1.0 /
    (
        u_isik.m_constant +
        u_isik.m_linear * uzaklik +
        u_isik.m_quadratic * uzaklik * uzaklik
    );
            
    //isik ile yuzey vektoru arasindaki fark [-1,1]
    //0 dik -1 genis aci 1 dar aci
    float diff = max(dot(N, L), 0.0f);    
    vec3 diffuse = diff * u_isik.m_renk;

    vec3 viewDir = normalize(u_cameraPos - fragPos);
    vec3 reflectDir = reflect(-L, N);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), u_isik.m_specPow);
    
    vec3 specular = u_isik.m_specularStrength * spec * u_isik.m_renk;
    
    diffuse *= isikZayiflamasi;
    specular *= isikZayiflamasi;

    //ambient + diffuse
    vec3 result = (ambient + diffuse + specular) * u_objectColor;    

    //kaplama rengi
    //vec4 texColor = texture(u_texture, textCoord);
    FragColor = vec4(result, 1.0f);
    //FragColor = vec4(texColor.rgb * result, texColor.a);          
} 
