

#version 330 core

layout(location = 0) in vec4 a_first;
layout(location = 1) in vec4 a_second;
layout(location = 2) in vec4 a_third;

out vec3 v_worldPosition;
out vec3 v_worldNormal;

// rotation
uniform mat4 u_rotation;

uniform mat4 u_viewProjection;


vec4 rotateVertex(vec4 vertex)
{
    return u_rotation * vertex;
}
vec3 projection(vec4 vertex)
{
    float strength = 0.3f;
    float denominator = 1.0 - strength * vertex[3];
    vertex[0] = vertex[0] / denominator;
    vertex[1] = vertex[1] / denominator;
    vertex[2] = vertex[2] / denominator;
    return vertex.xyz;
}


void main()
{
    v_worldPosition =  projection(rotateVertex(a_first));
    v_worldPosition_second =  projection(rotateVertex(a_second));
    v_worldPosition_third =  projection(rotateVertex(a_third));

    v_worldNormal = cross(v_worldPosition_second - v_worldPosition, v_worldPosition_third - v_worldPosition);
    gl_Position = u_viewProjection * vec4(v_worldPosition, 1.0);
}

