#version 330 core

struct Material {
	vec3 ambient;
	vec3 diffuse;
	vec3 specular;
	float shininess;
};

in vec3 worldPosition;
in vec3 worldNormal;
in vec3 surfaceColor;
in vec2 textureCoord;

uniform sampler2D textureUnitID;
uniform int useTexture = 0;

uniform Material material;

out vec4 fragColor;

void main(void)
{
	vec3 base = useTexture != 0 ? texture(textureUnitID, textureCoord).rgb * surfaceColor : surfaceColor;
	fragColor = vec4(material.ambient * base, 1.0);
}
