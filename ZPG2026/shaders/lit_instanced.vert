#version 330 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;
layout (location = 3) in vec2 uv;
layout (location = 4) in mat4 instanceMatrix;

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
	mat4 instanceModelMatrix = modelMatrix * instanceMatrix;
	vec4 worldPosition4 = instanceModelMatrix * vec4(position, 1.0);
	worldPosition = worldPosition4.xyz / worldPosition4.w;

	mat3 normalMatrix = transpose(inverse(mat3(instanceModelMatrix)));
	worldNormal = normalMatrix * normal;

	if (colorMode == 1) {
		surfaceColor = color;
	}
	else if (colorMode == 2) {
		surfaceColor = gl_VertexID > 36443 ? objectColor : vec3(0.36, 0.18, 0.07);
	}
	else {
		surfaceColor = objectColor;
	}

	textureCoord = uv * textureScale;
	gl_Position = projectionMatrix * viewMatrix * worldPosition4;
}
