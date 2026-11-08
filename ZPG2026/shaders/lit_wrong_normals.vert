#version 330 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;
layout (location = 3) in vec2 uv;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

uniform int colorMode;
uniform vec3 objectColor;
uniform float textureScale = 1.0;

out vec3 worldPosition;
out vec3 worldNormal;
out vec3 surfaceColor;
out vec2 textureCoord;

void main(void)
{
	vec4 worldPosition4 = modelMatrix * vec4(position, 1.0);
	worldPosition = worldPosition4.xyz / worldPosition4.w;

	worldNormal = mat3(modelMatrix) * normal; // wrong on purpose (exercise 7)

	surfaceColor = colorMode == 1 ? color : objectColor;
	textureCoord = uv * textureScale;
	gl_Position = projectionMatrix * viewMatrix * worldPosition4;
}
