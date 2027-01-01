#version 330 core
out vec4 FragColor;

in vec3 ourColor;
in vec2 ourTextCoord;

uniform sampler2D texture1;
uniform sampler2D texture2;
uniform float mixValue;

void main()
{
    FragColor = mix(texture(texture1, ourTextCoord), texture(texture2, ourTextCoord), mixValue);
}
