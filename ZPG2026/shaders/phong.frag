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
	float alpha;
	float beta;
	int edge;
};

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

uniform Light lights[MAX_LIGHTS];
uniform int lightCount;
uniform Material material;
uniform vec3 cameraPosition;

out vec4 fragColor;

void main(void)
{
	vec3 objectColor = useTexture != 0 ? texture(textureUnitID, texCoord).rgb * surfaceColor : surfaceColor;
	vec3 normal = normalize(worldNormal);
	vec3 viewDir = normalize(cameraPosition - worldPos);

	// ambient
	vec3 ambient = material.ambient * objectColor;
	vec3 finalColor = ambient;

	for (int i = 0; i < lightCount; i++) {
		vec3 lightDir;
		float att = 1.0;
		if (lights[i].type == 1) {
			lightDir = normalize(-lights[i].direction);
		}
		else {
			lightDir = normalize(lights[i].position - worldPos);
			float dist = length(lights[i].position - worldPos);
			// attenuation
			att = 1.0 / (lights[i].constant + lights[i].linear * dist + lights[i].quadratic * dist * dist);
			if (lights[i].type == 2) {
				// spotlight
				float dotLF = dot(normalize(lights[i].direction), -lightDir);
				float alpha = lights[i].alpha;
				float beta = lights[i].beta;
				float intens;
				if (lights[i].edge == 0) {
					intens = dotLF > alpha ? 1.0 : 0.0;
				}
				else if (lights[i].edge == 1) {
					intens = clamp((dotLF - alpha) / (beta - alpha), 0.0, 1.0);
				}
				else {
					intens = smoothstep(alpha, beta, dotLF);
				}
				att *= intens;
			}
		}

		// diffuse
		float dotLN = dot(lightDir, normal);
		float diff = max(dotLN, 0.0);
		vec3 diffuse = diff * material.diffuse * objectColor;

		// specular
		vec3 reflectDir = reflect(-lightDir, normal);
		float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
		if (dotLN < 0.0) {
			spec = 0.0;
		}
		vec3 specular = spec * material.specular;

		finalColor += att * lights[i].color * (diffuse + specular);
	}

	fragColor = vec4(finalColor, 1.0);
}
