#version 330 core
layout (location = 0) in vec3 aPos;
out vec4 ourColor;
uniform float xOffset;
uniform float yOffset;
void main()
{
   gl_Position = vec4(aPos.x + xOffset, aPos.y + yOffset, aPos.z, 1.0);
   ourColor = vec4(0.5, 0.0, 0.0, 1.0);
}