



R"POLY_VTX_SHADER(
#version 330 core

#extension GL_ARB_shader_storage_buffer_object : require

layout(location = 0) in vec2 a_quadPosition;

noperspective out vec2 v_uv;
flat out int v_instanceID;

// Camera
uniform mat4 u_viewProjection;
uniform mat4 u_invView;
uniform vec3 u_cameraPos;

uniform mat4 u_rotation;

// Capsule
uniform int u_quadPerPrimitive;
uniform float u_radius;

// Vertex-set data
layout(std430, binding = 0) buffer PolytopeNodesData
{
    vec4 u_nodeVertices[];
};

// Two consecutive vec4 values per edge
layout(std430, binding = 1) buffer PolytopeEdgeIndicesData
{
    int u_edgeIndices[];
};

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
    v_instanceID = gl_InstanceID;

    int edgeIndex = gl_InstanceID / u_quadPerPrimitive;
    int quadType = gl_InstanceID % u_quadPerPrimitive;

    float r = u_radius;

    vec3 a = projection(rotateVertex(u_nodeVertices[u_edgeIndices[edgeIndex * 2]]));
    vec3 b = projection(rotateVertex(u_nodeVertices[u_edgeIndices[edgeIndex * 2 + 1]]));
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


    vec3 pointNear;
    vec3 pointFar;

    if(da < db)
    {
        pointNear = a;
        pointFar = b;
    }
    else
    {
        pointNear = b;
        pointFar = a;
    }

    vec3 pointCenter = (pointNear + pointFar) * 0.5;
    float semiSegmentLength = length(pointFar - pointNear) * 0.5;
    
    vec3 pointClosest = pointNear + normalize(pointFar - pointNear) * dot(normalize(pointFar - pointNear), u_cameraPos - pointNear);


    float dc = length(pointClosest - u_cameraPos);
    float dn = length(pointNear - u_cameraPos);
    float df = length(pointFar - u_cameraPos);
    dc = max(dc, r * 1.01);
    dn = max(dn, r * 1.01);
    df = max(df, r * 1.01);
    float correctRadius_Near = r * dn / sqrt(dn * dn - r * r);
    float correctRadius_Far = r * df / sqrt(df * df - r * r);
    float correctRadius_Closest = r * dc / sqrt(dc * dc - r * r);


    vec3 viewDir_closest = normalize(pointClosest - u_cameraPos);
    vec3 viewDir_near = normalize(pointNear - u_cameraPos);
    vec3 viewDir_far = normalize(pointFar - u_cameraPos);

    vec3 RIGHT_NF = normalize(pointFar - pointNear);
    vec3 UP_NF = normalize(cross(RIGHT_NF, viewDir_near));  //is the same for every point of ab
    vec3 FORWARD_NF = normalize(cross(RIGHT_NF, UP_NF));  //is the same for every point of ab
    vec3 RIGHT_NEAR = normalize(cross(UP_NF, viewDir_near));  //opposed to RIGHT_NF
    vec3 RIGHT_FAR = normalize(cross(viewDir_far, UP_NF));  //along RIGHT_NF




    if (cameraOnEdgeProj_H < r)  // inside cylinder but outside segment
    {
        vec3 worldPosition_near = pointNear + (RIGHT_NEAR  * a_quadPosition.x + UP_NF * a_quadPosition.y) * correctRadius_Near;
        gl_Position = u_viewProjection * vec4(worldPosition_near, 1.0);
        v_uv = (gl_Position.xy / gl_Position.w) * 0.5 + 0.5;
        return;
    }


    if (quadType == 0)
    {
        vec3 worldPosition_near = pointNear + (RIGHT_NEAR * a_quadPosition.x + UP_NF * a_quadPosition.y) * correctRadius_Closest;
        gl_Position = u_viewProjection * vec4(worldPosition_near, 1.0);
        v_uv = (gl_Position.xy / gl_Position.w) * 0.5 + 0.5;
    }
    else if (quadType == 1)
    {
        vec3 worldPosition_far = pointFar + (RIGHT_FAR * a_quadPosition.x + UP_NF * a_quadPosition.y) * correctRadius_Closest;
        gl_Position = u_viewProjection * vec4(worldPosition_far, 1.0);
        v_uv = (gl_Position.xy / gl_Position.w) * 0.5 + 0.5;
    }
    else
    {
        vec3 worldPosition_cylinder = pointCenter +  RIGHT_NF * semiSegmentLength * a_quadPosition.x + UP_NF * correctRadius_Closest * a_quadPosition.y;
        gl_Position = u_viewProjection * vec4(worldPosition_cylinder, 1.0);
        v_uv = (gl_Position.xy / gl_Position.w) * 0.5 + 0.5;
    }

}

)POLY_VTX_SHADER"
