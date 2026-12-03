#version 330 core

struct Material {
	vec3 ambient;
	vec3 diffuse;
	vec3 specular;
	float shininess;
};

in vec3 worldPos;
in vec3 worldNormal;
in vec3 surfaceColor;
in vec2 texCoord;

uniform sampler2D textureUnitID;
uniform int useTexture = 0;

uniform Material material;

out vec4 fragColor;

void main(void)
{
	vec3 objectColor = useTexture != 0 ? texture(textureUnitID, texCoord).rgb * surfaceColor : surfaceColor;

	// ambient
	vec3 ambient = material.ambient * objectColor;
	fragColor = vec4(ambient, 1.0);
}
