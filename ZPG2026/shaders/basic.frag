#version 330 core

in vec3 vertexNormal;
out vec4 FragColor;

void main()
{
	FragColor = abs(vec4(vertexNormal, 1.0));
}
