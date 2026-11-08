#version 330 core

uniform mat4 modelMatrix = mat4(1.0);
uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);

layout (location = 0) in vec3 vp;
layout (location = 1) in vec3 norm;

out vec3 vertexNormal;

void main()
{
	vertexNormal = norm;
	gl_Position = projectionMatrix * viewMatrix * modelMatrix * vec4(vp, 1.0);
}
