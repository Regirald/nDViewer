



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




    vec3 pointNear;
    vec3 pointFar;
    float correctRadiusNear;
    float correctRadiusFar;

    if(da < db)
    {
        pointNear = a;
        pointFar = b;
        correctRadiusNear = correctRadius_CA;
        correctRadiusFar = correctRadius_CB;
    }
    else
    {
        pointNear = b;
        pointFar = a;
        correctRadiusNear = correctRadius_CB;
        correctRadiusFar = correctRadius_CA;
    }


    vec3 viewDir_near = normalize(pointNear - u_cameraPos);
    vec3 viewDir_far = normalize(pointFar - u_cameraPos);

    vec3 RIGHT_NF = normalize(pointFar - pointNear);
    vec3 UP_NF = normalize(cross(RIGHT_NF, viewDir_near));
    vec3 RIGHT_NEAR = normalize(cross(UP_NF, viewDir_near));  //opposed to RIGHT_NF
    vec3 RIGHT_FAR = normalize(cross(viewDir_far, UP_NF));  //along RIGHT_NF

    vec3 pointNear_up = pointNear + UP_NF * correctRadiusNear;
    vec3 pointNear_right = pointNear + RIGHT_NEAR * correctRadiusNear;
    vec3 pointFar_right = pointFar + RIGHT_FAR * correctRadiusFar;


    vec4 pointNear_proj = u_viewProjection * vec4(pointNear, 1.0);
    vec4 pointFar_proj = u_viewProjection * vec4(pointFar, 1.0);
    vec4 pointNear_up_proj = u_viewProjection * vec4(pointNear_up, 1.0);
    vec4 pointNear_right_proj = u_viewProjection * vec4(pointNear_right, 1.0);
    vec4 pointFar_right_proj = u_viewProjection * vec4(pointFar_right, 1.0);

    vec2 ndc_near = pointNear_proj.xy / pointNear_proj.w;
    vec2 ndc_far = pointFar_proj.xy / pointFar_proj.w;
    vec2 ndc_near_up = pointNear_up_proj.xy / pointNear_up_proj.w;
    vec2 ndc_near_right = pointNear_right_proj.xy / pointNear_right_proj.w;
    vec2 ndc_far_right = pointFar_right_proj.xy / pointFar_right_proj.w;

    vec2 RIGHT_NF_proj = normalize(ndc_far - ndc_near);
    vec2 UP_NF_proj = normalize(ndc_near_up - ndc_near);

    float correctRadius_Near_proj = length(ndc_near_up - ndc_near);

    vec2 ndc;

    if (cameraOnEdgeProj_H < r)
    {
        vec3 worldPosition_near = pointNear + (RIGHT_NEAR * correctRadiusNear * a_quadPosition.x) + (UP_NF * correctRadiusNear * a_quadPosition.y);
        gl_Position = u_viewProjection * vec4(worldPosition_near, 1.0);
        v_uv = (gl_Position.xy / gl_Position.w) * 0.5 + 0.5;
        return;
    }

    if (a_quadPosition.x > 0.0)
    {
        ndc = ndc_far_right + UP_NF_proj * correctRadius_Near_proj * a_quadPosition.y;
    }
    else
    {
        ndc = ndc_near_right + UP_NF_proj * correctRadius_Near_proj * a_quadPosition.y;
    }

    gl_Position = vec4(ndc, 0.0, 1.0);

    v_uv = ndc * 0.5 + 0.5;
}

)POLY_VTX_SHADER"
