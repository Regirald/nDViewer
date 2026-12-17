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

// rotation
uniform mat4 u_rotation;

// Sphere selection
uniform int u_quadPerPrimitive;
uniform float u_radius;

// Vertex-set data
layout(std430, binding = 0) buffer PolytopeNodesData
{
    vec4 u_nodeVertices[];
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

    int nodeIndex = gl_InstanceID / u_quadPerPrimitive;

    //vec4 vertex = u_nodeVertices[nodeIndex];
    vec4 vertex = rotateVertex(u_nodeVertices[nodeIndex]);
   
    vec3 centerWorld = projection(vertex);


    // Direction from camera to sphere center
    vec3 viewDir = normalize(centerWorld - u_cameraPos);

    float d = length(centerWorld - u_cameraPos);
    float r = u_radius;

    if (d - r < 0.0) // Camera is inside the sphere -> quad go full scree
    {
        gl_Position = vec4(a_quadPosition, 0.0, 1.0);
        v_uv = (gl_Position.xy / gl_Position.w) * 0.5 + 0.5;
        return; 
    }

    d = max(d, r * 1.01);
    float billboardRadius = r * d / sqrt(d * d - r * r);

    // Camera-facing orthonormal basis
    vec3 right = normalize(cross(viewDir, normalize(u_invView[1].xyz)));
    vec3 up = normalize(cross(right, viewDir));

    // Construct billboard vertex
    vec3 worldPosition = centerWorld + (right * a_quadPosition.x + up * a_quadPosition.y) * billboardRadius;

    gl_Position = u_viewProjection * vec4(worldPosition, 1.0);

    v_uv = (gl_Position.xy / gl_Position.w) * 0.5 + 0.5;
}

)POLY_VTX_SHADER"