#version 330 core
in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoord;

out vec4 FragColor;

uniform vec3 objectColor;
uniform vec3 lightDir;     // direction the light travels
uniform vec3 lightColor;

void main()
{
    vec3 n = normalize(Normal);
    float diff = max(dot(n, normalize(-lightDir)), 0.0);
    vec3 ambient = 0.25 * lightColor;
    vec3 result = (ambient + diff * lightColor) * objectColor;
    FragColor = vec4(result, 1.0);
}
