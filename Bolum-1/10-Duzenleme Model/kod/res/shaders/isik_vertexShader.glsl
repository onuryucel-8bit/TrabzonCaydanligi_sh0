#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;

uniform mat4x4 u_transform;
uniform mat3x3 u_normalMatrix;

flat out vec3 normal;

void main()
{
    gl_Position = u_transform * vec4(aPos, 1.0);    

    //yolla
    normal = normalize(u_normalMatrix * aNormal);       
}