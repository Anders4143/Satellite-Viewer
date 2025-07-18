#version 330 core

layout(location = 0) in vec2 quadPos;      // [-0.5, 0.5] square
layout(location = 3) in vec2 texCoord;

layout(location = 1) in vec3 instancePos;  // Per-instance
layout(location = 2) in float instanceSize;

uniform mat4 projection;
uniform mat4 view;
uniform vec3 cameraRight;
uniform vec3 cameraUp;

out vec2 TexCoord;

void main()
{
    vec3 offset = (cameraRight * quadPos.x + cameraUp * quadPos.y) * instanceSize;
    vec3 pos = instancePos + offset;

    gl_Position = projection * view * vec4(pos, 1.0);
    TexCoord = texCoord;
}