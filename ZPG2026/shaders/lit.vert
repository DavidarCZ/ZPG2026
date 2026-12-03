#version 330 core

layout (location = 0) in vec3 vp;
layout (location = 1) in vec3 vn;
layout (location = 2) in vec3 vertexColor;
layout (location = 3) in vec2 uv;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;
uniform mat3 normalMatrix;

uniform int colorMode;
uniform vec3 objectColor;
uniform float textureScale = 1.0;

out vec3 worldPos;
out vec3 worldNormal;
out vec3 surfaceColor;
out vec2 texCoord;

void main(void)
{
	vec4 worldPos4 = modelMatrix * vec4(vp, 1.0);
	worldPos = worldPos4.xyz / worldPos4.w;

	// normal
	worldNormal = normalMatrix * vn;

	if (colorMode == 1) {
		surfaceColor = vertexColor;
	}
	else if (colorMode == 2) {
		surfaceColor = gl_VertexID > 36443 ? objectColor : vec3(0.36, 0.18, 0.07);
	}
	else {
		surfaceColor = objectColor;
	}

	texCoord = uv * textureScale;
	gl_Position = projectionMatrix * viewMatrix * worldPos4;
}
