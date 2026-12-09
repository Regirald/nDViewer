R"POLY_FACE_FS(
#version 330 core

in vec3 v_worldPosition;
in vec3 v_worldNormal;

uniform vec3 u_cameraPos;
uniform vec3 u_lightDir;

out vec4 fragColor;

void main()
{
	vec3 normal = normalize(v_worldNormal);
	if (!gl_FrontFacing)
		normal = -normal;

	vec3 lightDirection = normalize(u_lightDir);
	float diffuse = max(dot(normal, lightDirection), 0.0);
	float viewLight = pow(max(dot(reflect(-lightDirection, normal), normalize(u_cameraPos - v_worldPosition)), 0.0), 24.0);

	vec3 baseColor = vec3(0.20, 0.52, 0.85);
	vec3 color = baseColor * (0.25 + 0.75 * diffuse) + vec3(0.18) * viewLight;
	fragColor = vec4(color, 1.0);
}

)POLY_FACE_FS"
