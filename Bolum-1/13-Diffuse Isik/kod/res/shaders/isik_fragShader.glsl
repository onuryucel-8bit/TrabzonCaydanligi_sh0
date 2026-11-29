#version 330 core

//Girdi
in vec3 normal;
in vec2 textCoord;

//Cikti
out vec4 FragColor;

//uniform
//=======================//
uniform vec3 u_light;
uniform vec3 u_isikRengi;
uniform sampler2D u_texture;
uniform float u_ambient;
//=======================//

void main()
{    
    //isik yonunu birim hale getir    
    vec3 L = normalize(u_light);
    //yuzey dik vektoru
    vec3 N = normalize(normal);
    
    float diffuse = max(dot(N, L), 0.0f);
    
    //ambient + diffuse
    vec3 lighting = (u_ambient + diffuse) * u_isikRengi;

    //kaplama rengi
    vec4 texColor = texture(u_texture, textCoord);

    FragColor = vec4(texColor.rgb * lighting, texColor.a);          
} 



//#version 330 core
//
//in vec3 normal;
//
//out vec4 FragColor;
//
////uniform
////=======================//
//uniform vec3 u_light;
////=======================//
//
//void main()
//{    
//    FragColor = vec4(0.0f, 1.0f, 0.0f, 1.0f);
//} 