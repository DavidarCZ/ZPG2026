#version 330 core

in vec3 direction;

uniform samplerCube textureUnitID;

out vec4 fragColor;

void main(void)
{
	fragColor = texture(textureUnitID, direction);
}
