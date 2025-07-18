#version 330 core

in vec2 TexCoord;
out vec4 FragColor;

void main()
{
    float dist = length(TexCoord - vec2(0.5));
    if(dist > 0.5) discard; // Round points

    FragColor = vec4(1.0, 1.0, 1.0, 1.0);
}
