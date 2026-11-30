#version 330 core

#define MAX_LIGHTS 64

struct Light {
	int type;
	vec3 position;
	vec3 direction;
	vec3 color;
	float constant;
	float linear;
	float quadratic;
	float cutOff;
	float outerCutOff;
	int edge;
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
		vec3 L;
		float attenuation = 1.0;
		if (lights[i].type == 1) {
			L = normalize(-lights[i].direction);
		}
		else {
			vec3 toLight = lights[i].position - worldPosition;
			float distance = length(toLight);
			L = toLight / distance;
			attenuation = 1.0 / (lights[i].constant + lights[i].linear * distance + lights[i].quadratic * distance * distance);
			if (lights[i].type == 2) {
				float dotLF = dot(normalize(lights[i].direction), -L);
				float intens;
				if (lights[i].edge == 0) {
					intens = dotLF < lights[i].cutOff ? 0.0 : 1.0;
				}
				else if (lights[i].edge == 1) {
					intens = clamp((dotLF - lights[i].outerCutOff) / (lights[i].cutOff - lights[i].outerCutOff), 0.0, 1.0);
				}
				else {
					intens = smoothstep(lights[i].outerCutOff, lights[i].cutOff, dotLF);
				}
				attenuation *= intens;
			}
		}

		float NdotL = dot(N, L);
		vec3 diffuse = material.diffuse * max(NdotL, 0.0) * base;

		result += attenuation * lights[i].color * diffuse;
	}

	fragColor = vec4(result, 1.0);
}
