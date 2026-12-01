R"POLY_VTX_SHADER(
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
    float semiLength = length(b - a) * 0.5;
    vec3 centerEdge = (a + b) * 0.5;

    vec3 viewDir = normalize(centerEdge - u_cameraPos);
    vec3 right = normalize(cross(viewDir, normalize(u_invView[1].xyz)));
    vec3 up = normalize(cross(right, viewDir));

    vec3 ab = b - a;
    vec3 ab_up = normalize(cross(ab, viewDir));
    vec3 ab_right = normalize(cross(viewDir, ab_up));
    
    
    vec3 worldPosition = centerEdge 
                        + ab_right * a_quadPosition.x * (semiLength * dot(ab_right, ab) + u_radius)
                        + ab_up * a_quadPosition.y * (semiLength * dot(ab_up, ab) + u_radius);


   
    gl_Position = u_viewProjection * vec4(worldPosition, 1.0);


    v_uv = (gl_Position.xy / gl_Position.w) * 0.5 + 0.5;
}

)POLY_VTX_SHADER"