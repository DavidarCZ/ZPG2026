#version 330 core

in vec3 clockColor;
out vec4 FragColor;

void main()
{
	FragColor = vec4(clockColor, 1.0);
}
