#version 330 core

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;
uniform float redHandAngle;
uniform float greenHandAngle;
uniform float blueHandAngle;

layout (location = 0) in vec3 vp;
layout (location = 1) in vec3 norm;
layout (location = 2) in vec3 vertexColor;

out vec3 clockColor;

vec3 rotateHand(vec3 position, float angleDegrees)
{
	float angle = radians(angleDegrees);
	float cosine = cos(angle);
	float sine = sin(angle);
	vec2 rotated = mat2(cosine, sine, -sine, cosine) * position.xy;
	position.xy = rotated;
	return position;
}

void main()
{
	vec3 position = vp;

	if (vertexColor.r > 0.9 && vertexColor.g < 0.1 && vertexColor.b < 0.1) {
		position = rotateHand(position, redHandAngle);
	}
	else if (vertexColor.g > 0.9 && vertexColor.r < 0.1 && vertexColor.b < 0.1) {
		position = rotateHand(position, greenHandAngle);
	}
	else if (vertexColor.b > 0.9 && vertexColor.r < 0.1 && vertexColor.g < 0.1) {
		position = rotateHand(position, blueHandAngle);
	}

	clockColor = vertexColor;
	if (vertexColor.r > 0.9 && vertexColor.g > 0.9 && vertexColor.b < 0.1) {
		clockColor = vec3(5.0, 195.0, 222.0) / 255.0;
	}

	gl_Position = projectionMatrix * viewMatrix * modelMatrix * vec4(position, 1.0);
}
