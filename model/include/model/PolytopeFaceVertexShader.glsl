
R"POLY_VTX_SHADER(


#version 330 core

layout(location = 0) in vec4 a_first;
layout(location = 1) in vec4 a_second;
layout(location = 2) in vec4 a_third;

out vec3 v_worldPosition;
out vec3 v_worldNormal;

uniform mat4 u_rotation;
uniform mat4 u_viewProjection;

vec4 rotateVertex(vec4 vertex)
{
    return u_rotation * vertex;
}

vec3 projection(vec4 vertex)
{
    float strength = 0.3;
    float denominator = 1.0 - strength * vertex.w;

    return vertex.xyz / denominator;
}

void main()
{
    vec4 first4D = rotateVertex(a_first);
    vec4 second4D = rotateVertex(a_second);
    vec4 third4D = rotateVertex(a_third);


    vec3 first = projection(first4D);
    vec3 second = projection(second4D);
    vec3 third = projection(third4D);

    vec3 normal = normalize(cross(second - first, third - first));

    v_worldPosition = first;
    v_worldNormal = normal;

    gl_Position = u_viewProjection * vec4(first, 1.0);
}

)POLY_VTX_SHADER"