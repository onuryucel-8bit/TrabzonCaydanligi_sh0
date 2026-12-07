#version 330 core

//cikti
out vec4 FragColor;

//uniform
uniform vec3 u_color;

void main()
{
    FragColor = vec4(u_color, 1.0);
}

//isigin nerde oldugu gostermeye yarayan isik modelleri kullaniyor