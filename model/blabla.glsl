
#version 330 core

#extension GL_ARB_shader_storage_buffer_object : require

layout(location = 0) in vec2 a_quadPosition;
noperspective out vec2 v_uv;

// Camera
uniform mat4 u_viewProjection;
uniform mat4 u_invView;
uniform vec3 u_cameraPos;


// Sphere selection
uniform int u_currentSphereIndex;
uniform float u_radius;
uniform bool u_isEdge;

// Edge endpoint data: two consecutive vec4 values per edge
layout(std430, binding = 1) buffer PolytopeEdgeData
{
    vec4 u_edgeVertices[];
};

void main()
{

    int edgeOffset = u_currentSphereIndex * 2;
    vec3 a = u_edgeVertices[edgeOffset].xyz;
    vec3 b = u_edgeVertices[edgeOffset + 1].xyz;
    vec3 centerEdge = (a + b) * 0.5;
    vec4 a_proj = u_viewProjection * vec4(a, 1.0);
    vec4 b_proj = u_viewProjection * vec4(b, 1.0);
    float semiLength_proj = length(b_proj - a_proj) * 0.5;
    vec4 center_proj = u_viewProjection * vec4((a + b) * 0.5, 1.0);

    vec2 right_proj = normalize(b_proj.xy / b_proj.w - a_proj.xy / a_proj.w);
    vec2 up_proj = vec2(-right_proj.y, right_proj.x);    






    // Direction from camera to sphere center
    vec3 viewDir = normalize(centerEdge - u_cameraPos);

    // Camera-facing orthonormal basis
    vec3 right = normalize(cross(viewDir, normalize(u_invView[1].xyz)));
    vec3 up = normalize(cross(right, viewDir));

    vec3 a_radius = a + right * u_radius;
    vec3 b_radius = b + right * u_radius;
    vec3 a_radius_proj = u_viewProjection * vec4(a_radius, 1.0);
    vec3 b_radius_proj = u_viewProjection * vec4(b_radius, 1.0);
    float a_radius_proj_length = length(a_radius_proj.xy / a_radius_proj.w - a_proj.xy / a_proj.w);
    float b_radius_proj_length = length(b_radius_proj.xy / b_radius_proj.w - b_proj.xy / b_proj.w);

    gl_Position = center_proj 
                + (right_proj * a_quadPosition.x * (a_radius_proj_length + semiLength_proj)) 
                + (up_proj * a_quadPosition.y * (b_radius_proj_length + semiLength_proj));


    v_uv = (gl_Position.xy / gl_Position.w) * 0.5 + 0.5;
}

