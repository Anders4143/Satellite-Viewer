#version 330 core
out vec4 FragColor; 

in vec3 Normal;
in vec3 FragPos;
in vec2 TexCoord;

uniform vec3 objectColor;
uniform vec3 lightColor;
uniform vec3 lightPos;
uniform vec3 viewPos;

uniform sampler2D dayTexture;
uniform sampler2D nightTexture;
uniform sampler2D cloudTexture;

uniform float time;
  
void main()
{   
    vec2 flippedUV = vec2(1.0 - TexCoord.x, TexCoord.y);
    //vec3 color = texture(ourTexture, flippedUV ).rgb;

    float ambientStrength = 0.2;
    vec3 ambient = ambientStrength * lightColor;

    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * lightColor;

    float specularStrength = 0.5;
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
    vec3 specular = specularStrength * spec * lightColor;

    vec3 totalLight = ambient + diffuse + specular;

    //-----------------------------------------------------
    // Sample both textures
    vec3 lowTex = texture(nightTexture, flippedUV).rgb;
    vec3 highTex = texture(dayTexture, flippedUV).rgb;
    vec2 movingUV = flippedUV + vec2(time * 0.0005, 0.0);
    vec3 cloudTex = texture(cloudTexture, movingUV).rgb;

    // Extract emission from night texture (bright areas only)
    float nightLightMask = smoothstep(0.6, 1.0, lowTex.r + lowTex.g + lowTex.b); // crude threshold
    vec3 emission = lowTex * nightLightMask * 1.3; // scale to boost intensity

    // Determine if we're on the dark side
    float facingAway = smoothstep(0.3, 1.0, 1.0 - dot(norm, lightDir));
    //step(dot(norm, lightDir), 0.05); // 1 if shadowed, 0 if lit
    emission *= facingAway;

    //creating cloud mask
    float cloudMask = dot(cloudTex, vec3(0.333));
    cloudMask = clamp(cloudMask * 1.5, 0.0, 1.0);

    // Mix between textures
    vec3 blendedTexture = mix(highTex, vec3(1.0), cloudMask * 0.8);

    vec3 result = totalLight * blendedTexture + emission;// + clouds;
    FragColor = vec4(result, 1.0);
}