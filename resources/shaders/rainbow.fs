#version 330 core
out vec4 FragColor; 

in vec3 ourColor;
in vec2 TexCoord;

uniform sampler2D texture1;
uniform sampler2D texture2;
uniform float mixValue;
  
void main()
{
    //FragColor = mix(texture(texture1, TexCoord), texture(texture2, vec2(1 - TexCoord.x, TexCoord.y)), 0.2);// flips the smile along the y axis
    FragColor = mix(texture(texture1, TexCoord), texture(texture2, TexCoord), mixValue);
    //FragColor = texture(ourTexture, TexCoord) * vec4(ourColor, 1.0); //to sample a texture we use built in texture function
    // first arg is a texture sampler and the 2nd is the corresponding texture coords
    //FragColor = vec4(ourColor, 1.0);
}