#version 330 core

flat in vec3 normal;

out vec4 FragColor;

//uniform
//=======================//
uniform vec3 u_light;
//=======================//

void main()
{
    //isik yonunu birim hale getir    
    vec3 normalLight = normalize(u_light);
    
    //yuzey dik vektoru ile isik yonu arasinda nokta carpimi yap
    float isikGucu = max(dot(normalize(normal), normalLight), 0.0);

    FragColor = vec4(0.0f, isikGucu, 0.0f, 1.0f);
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