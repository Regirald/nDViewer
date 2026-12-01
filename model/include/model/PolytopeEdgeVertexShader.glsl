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


float cross2D(vec2 a, vec2 b)
{
    return a.x * b.y - a.y * b.x;
}

vec2 toLocal2D(vec3 v, vec3 right, vec3 up)
{
    return vec2(
        dot(v, right),
        dot(v, up)
    );
}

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
    float r = u_radius;

    int edgeOffset = u_currentSphereIndex * 2;
    vec3 a = u_edgeVertices[edgeOffset].xyz;
    vec3 b = u_edgeVertices[edgeOffset + 1].xyz;
    vec3 ab = b - a;
    vec3 ba = a - b;

    vec3 viewDir_a = normalize(a - u_cameraPos);
    vec3 viewDir_b = normalize(b - u_cameraPos);

    float da = length(a - u_cameraPos);
    float db = length(b - u_cameraPos);


    // Camera inside Capsule test
    float cameraOnEdgeProj = da * dot(normalize(ab), viewDir_a);
    float cameraOnEdgeProj_H = sqrt(da * da - cameraOnEdgeProj * cameraOnEdgeProj);
    if (da <= r || db <= r || (dot(ab, viewDir_a) * dot(ab, viewDir_b) < 0.0 && cameraOnEdgeProj_H < r))
    {
        gl_Position = vec4(a_quadPosition, 0.0, 1.0);

        v_uv = (gl_Position.xy / gl_Position.w) * 0.5 + 0.5;
        return;
    }
    //


    da = max(da, r * 1.01);
    db = max(db, r * 1.01);
    float correctRadius_CA = r * da / sqrt(da * da - r * r);
    float correctRadius_CB = r * db / sqrt(db * db - r * r);

    //plane coordinate system
    vec3 UP_AB = normalize(cross(viewDir_a, ab));
    vec3 UP_BA = normalize(cross(viewDir_b, ba));
    vec3 RIGHT_AB = normalize(ab);
    vec3 RIGHT_BA = normalize(ba);
    vec3 FORWARD_AB = normalize(cross(UP_AB, RIGHT_AB));
    vec3 FORWARD_BA = normalize(cross(UP_BA, RIGHT_BA));

    vec3 RIGHT_A = normalize(cross(viewDir_a, UP_AB));
    vec3 RIGHT_B = normalize(cross(viewDir_b, UP_BA));  

    vec3 Q_a = a + RIGHT_A * correctRadius_CA;
    vec3 Q_b = b + RIGHT_B * correctRadius_CB;

    vec3 CQ_a = normalize(Q_a - u_cameraPos);
    vec3 CQ_b = normalize(Q_b - u_cameraPos); 

    float IA = cross2D(toLocal2D(u_cameraPos - a, RIGHT_AB, FORWARD_AB), toLocal2D(CQ_a, RIGHT_AB, FORWARD_AB))
             / cross2D(toLocal2D(RIGHT_AB, RIGHT_AB, FORWARD_AB), toLocal2D(CQ_a, RIGHT_AB, FORWARD_AB));

    float IB = cross2D(toLocal2D(u_cameraPos - b, RIGHT_BA, FORWARD_BA), toLocal2D(CQ_b, RIGHT_BA, FORWARD_BA))
             / cross2D(toLocal2D(RIGHT_BA, RIGHT_BA, FORWARD_BA), toLocal2D(CQ_b, RIGHT_BA, FORWARD_BA));

    vec3 worldPosition_a = a + (RIGHT_AB * IA * a_quadPosition.x) + (UP_AB * r * a_quadPosition.y);
    vec3 worldPosition_b = b + (RIGHT_BA * IB * a_quadPosition.x) + (UP_AB * r * a_quadPosition.y);
   
    //


        gl_Position = u_viewProjection * vec4(worldPosition_a, 1.0);


    v_uv = (gl_Position.xy / gl_Position.w) * 0.5 + 0.5;
}

)POLY_VTX_SHADER"
