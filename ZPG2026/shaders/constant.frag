#version 330 core

in vec3 worldPos;
in vec3 worldNormal;
in vec3 surfaceColor;
in vec2 texCoord;

uniform sampler2D textureUnitID;
uniform int useTexture = 0;

out vec4 fragColor;

void main(void)
{
	vec3 objectColor = useTexture != 0 ? texture(textureUnitID, texCoord).rgb * surfaceColor : surfaceColor;
	fragColor = vec4(objectColor, 1.0);
}
