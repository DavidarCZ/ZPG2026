#version 330 core

in vec3 worldPosition;
in vec3 worldNormal;
in vec3 surfaceColor;
in vec2 textureCoord;

out vec4 fragColor;

void main(void)
{
	fragColor = vec4(textureCoord, 1.0, 1.0);
}
