#version 330 core

in vec2 TexCoord;
in vec3 pointColor;
out vec4 FragColor;

void main()
{
    float dist = length(TexCoord - vec2(0.5));
    if(dist > 0.5) discard; // Round points

    FragColor = vec4(pointColor, 1.0);
}
