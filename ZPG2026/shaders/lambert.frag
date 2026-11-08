#version 330 core

#define MAX_LIGHTS 8

struct Light {
	vec3 position;
	vec3 color;
	float constant;
	float linear;
	float quadratic;
};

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

uniform Light lights[MAX_LIGHTS];
uniform int lightCount;
uniform Material material;

out vec4 fragColor;

void main(void)
{
	vec3 base = useTexture != 0 ? texture(textureUnitID, textureCoord).rgb * surfaceColor : surfaceColor;
	vec3 N = normalize(worldNormal);
	vec3 result = vec3(0.0);

	for (int i = 0; i < lightCount; i++) {
		vec3 toLight = lights[i].position - worldPosition;
		float distance = length(toLight);
		vec3 L = toLight / distance;
		float attenuation = 1.0 / (lights[i].constant + lights[i].linear * distance + lights[i].quadratic * distance * distance);

		float NdotL = dot(N, L);
		vec3 diffuse = material.diffuse * max(NdotL, 0.0) * base;

		result += attenuation * lights[i].color * diffuse;
	}

	fragColor = vec4(result, 1.0);
}
