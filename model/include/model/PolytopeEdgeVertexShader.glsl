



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


    vec3 RIGHT_A = normalize(cross(viewDir_a, UP_AB));
    vec3 RIGHT_B = normalize(cross(viewDir_b, UP_BA));  




    vec3 worldPosition_a = a + (RIGHT_A * correctRadius_CA * a_quadPosition.x) + (UP_AB * correctRadius_CA * a_quadPosition.y);
    vec3 worldPosition_b = b + (-RIGHT_B * correctRadius_CB * a_quadPosition.x) + (UP_AB * correctRadius_CB * a_quadPosition.y);
   
    if (da < db && cameraOnEdgeProj_H < r)
    {
        worldPosition_a = a + (RIGHT_A * correctRadius_CA * a_quadPosition.x) + (UP_AB * correctRadius_CA * a_quadPosition.y);
        gl_Position = u_viewProjection * vec4(worldPosition_a, 1.0);
        v_uv = (gl_Position.xy / gl_Position.w) * 0.5 + 0.5;
        return;
    }



        vec4 projPosition_a = u_viewProjection * vec4(worldPosition_a, 1.0);
        vec4 projPosition_b = u_viewProjection * vec4(worldPosition_b, 1.0);

        vec2 ndc_a = projPosition_a.xy / projPosition_a.w;
        vec2 ndc_b = projPosition_b.xy / projPosition_b.w;

        vec2 AB_proj = normalize(vec2(u_viewProjection * vec4(b, 1.0) - u_viewProjection * vec4(a, 1.0)));
        vec2 UP_proj = vec2(-AB_proj.y, AB_proj.x);




        vec2 ndc;


        if (a_quadPosition.x > 0.0)
        {
            ndc.x = dot(AB_proj, ndc_a) > dot(AB_proj, ndc_b)
                ? ndc_a.x
                : ndc_b.x;
        }
        else
        {
            ndc.x = dot(AB_proj, ndc_a) < dot(AB_proj, ndc_b)
                ? ndc_a.x
                : ndc_b.x;
        }

        if ( a_quadPosition.y > 0.0)
        {
            ndc.y = dot(UP_proj, ndc_a) > dot(UP_proj, ndc_b)
                ? ndc_a.y
                : ndc_b.y;
        }
        else
        {
            ndc.y = dot(UP_proj, ndc_a) < dot(UP_proj, ndc_b)
                ? ndc_a.y
                : ndc_b.y;
        }


        gl_Position = vec4(ndc, 0.0, 1.0);

        v_uv = ndc * 0.5 + 0.5;
}

)POLY_VTX_SHADER"
