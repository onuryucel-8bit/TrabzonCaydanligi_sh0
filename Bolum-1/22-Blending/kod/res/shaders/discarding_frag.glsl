#version 330 core

//uniform
uniform sampler2D u_texture;   

//girdi
in vec2 textCoord;

//cikti
out vec4 FragColor;


void main()
{
    vec4 texColor = texture(u_texture, textCoord);

    if(texColor.a < 0.1)
    {
        discard;
    }
    FragColor = texColor;
}
