#version 330 core

layout (location = 0) in vec3 aPos;

//uniform
uniform mat4x4 u_transform;

void main()
{
    gl_Position = u_transform * vec4(aPos, 1.0);    
}