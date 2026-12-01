R"POLY_VTX_SHADER(
#version 330 core

#extension GL_ARB_shader_storage_buffer_object : require

layout(location = 0) in vec2 a_quadPosition;

noperspective out vec2 v_uv;

// Camera
uniform mat4 u_viewProjection;
uniform mat4 u_invView;
uniform vec3 u_cameraPos;

// Capsule
uniform int u_currentSphereIndex;
uniform float u_radius;
uniform bool u_isEdge;

// Two consecutive vec4 values per edge
layout(std430, binding = 1) buffer PolytopeEdgeData
{
    vec4 u_edgeVertices[];
};

vec3 rotate3D(
    vec3 point,
    vec3 pivot,
    vec3 axis,
    float angle
)
{
    vec3 v = point - pivot;
    axis = normalize(axis);

    return pivot
         + v * cos(angle)
         + cross(axis, v) * sin(angle)
         + axis * dot(axis, v) * (1.0 - cos(angle));
}

void main()
{
    int edgeOffset = u_currentSphereIndex * 2;

    vec3 a = u_edgeVertices[edgeOffset].xyz;
    vec3 b = u_edgeVertices[edgeOffset + 1].xyz;

    float r = u_radius;

    vec3 ab = b - a;
    vec3 centerEdge = (a + b) * 0.5;

    // Camera direction
    vec3 viewDir_a = normalize(a - u_cameraPos);
    vec3 viewDir_b = normalize(b - u_cameraPos);

    // --------------------------------------------------------
    // Camera inside either endpoint sphere:
    // Full-screen quad
    // --------------------------------------------------------

    float da = length(a - u_cameraPos);
    float db = length(b - u_cameraPos);

    float cameraOnEdgeProj = da * dot(normalize(ab), viewDir_a);
    float cameraOnEdgeProj_H = sqrt(da * da - cameraOnEdgeProj * cameraOnEdgeProj);
    if (da <= r || db <= r || (dot(ab, viewDir_a) * dot(ab, viewDir_b) < 0.0 && cameraOnEdgeProj_H < r))
    {
        gl_Position = vec4(a_quadPosition, 0.0, 1.0);

        v_uv = (gl_Position.xy / gl_Position.w) * 0.5 + 0.5;
        return;
    }
    da = max(da, r * 1.01);
    db = max(db, r * 1.01);
    float correctRadius_CA = r * da / sqrt(da * da - r * r);
    float correctRadius_CB = r * db / sqrt(db * db - r * r);

    float AB = length(ab);
    float PB = 1 / ((correctRadius_CA / correctRadius_CB) - 1 ) * AB;
    
    float correctRadius_AB = (correctRadius_CB / PB) * (PB + AB + correctRadius_CA);
    float correctRadius_BA = (correctRadius_CB / PB) * (PB - correctRadius_CB);

    vec3 UP_AB = normalize(cross(viewDir_a, ab));
    vec3 RIGHT_AB = normalize(ab);
    vec3 RIGHT_A = normalize(cross(viewDir_a, UP_AB));
    vec3 RIGHT_B = normalize(cross(viewDir_b, UP_AB));  
    vec3 UP_A = normalize(cross(viewDir_a, ab));
    vec3 UP_B = normalize(cross(viewDir_b, ab));


    vec3 worldPosition_a = a + (RIGHT_AB * (correctRadius_AB / dot(RIGHT_AB, RIGHT_A)) * a_quadPosition.x) + (UP_A * correctRadius_AB * a_quadPosition.y);
    vec3 worldPosition_b = b + (RIGHT_AB * (correctRadius_BA / dot(RIGHT_AB, RIGHT_B)) * a_quadPosition.x) + (UP_B * correctRadius_BA * a_quadPosition.y);
   
    //

    //check which point is outside the edge
    float outside_a = dot(worldPosition_a - a, ab);

    bool aOutside = outside_a < 0.0;

    if (outside_a < 0.0) //worldPosition_a is outside the edge
    {
        gl_Position = u_viewProjection * vec4(worldPosition_a, 1.0);
    }
    else
    {
        gl_Position = u_viewProjection * vec4(worldPosition_b, 1.0);
    }

    v_uv = (gl_Position.xy / gl_Position.w) * 0.5 + 0.5;
}

)POLY_VTX_SHADER"
