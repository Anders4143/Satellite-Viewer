#version 330 core
out vec4 FragColor; 

in vec2 TexCoord;

uniform sampler2D sunTexture;

void main()
{
    vec2 flippedUV = vec2(1.0 - TexCoord.x, TexCoord.y);
    vec3 sunTex = texture(sunTexture, flippedUV).rgb;
    FragColor = vec4(sunTex, 1.0);
}