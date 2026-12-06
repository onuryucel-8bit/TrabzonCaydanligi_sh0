#version 330 core

//uniform
uniform sampler2D u_texture;   

//girdi
in vec2 textCoord;

//cikti
out vec4 FragColor;

void main()
{    
    FragColor = texture(u_texture, textCoord);
}