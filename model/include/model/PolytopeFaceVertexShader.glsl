
R"POLY_VTX_SHADER(

#version 330 core

layout(location = 0) in vec3 a_position;
layout(location = 1) in vec3 a_normal;

out vec3 v_worldPosition;
out vec3 v_worldNormal;

uniform mat4 u_viewProjection;

void main()
{
    v_worldPosition = a_position;
    v_worldNormal = a_normal;
    gl_Position = u_viewProjection * vec4(a_position, 1.0);
}

)POLY_VTX_SHADER"