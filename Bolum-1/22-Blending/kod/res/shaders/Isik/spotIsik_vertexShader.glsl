#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTextCoord;

//uniform
uniform mat4x4 u_transform;
uniform mat4x4 u_model;
uniform mat3x3 u_normalMatrix;

//cikti
out vec3 normal;
out vec2 textCoord;
out vec3 fragPos;

void main()
{
    fragPos = vec3(u_model * vec4(aPos, 1.0));
    
    //yolla
    normal = normalize(u_normalMatrix * aNormal);       
    textCoord = aTextCoord;
    

    gl_Position = u_transform * vec4(fragPos, 1.0);    
}