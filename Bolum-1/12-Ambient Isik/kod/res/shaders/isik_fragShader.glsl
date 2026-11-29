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
//    vec3 normalLight = normalize(u_light);
//    
//    //yuzey dik vektoru ile isik yonu arasinda nokta carpimi yap
//    float isikGucu = max(dot(normal, normalLight),0.0f);
//    
//    vec3 isikRengi = u_isikRengi;
//
//    isikRengi *= isikGucu;

    //FragColor = texture(u_texture, textCoord);  
    
    FragColor = texture(u_texture, textCoord) * vec4(u_isikRengi, 1.0f) * u_ambient;  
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