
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


// Sphere selection
uniform int u_quadPerPrimitive;
uniform int u_vertexPerPrimitive;


// Vertex-set data
layout(std430, binding = 0) buffer PolytopeFaceData
{
    vec4 u_faceVertices[];
};

void main()
{
    v_instanceID = gl_InstanceID;

    int faceIndex = gl_InstanceID / u_quadPerPrimitive;
    int quadType = gl_InstanceID % u_quadPerPrimitive;


    vec3 centerWorld = u_faceVertices[faceIndex].xyz;


    // Direction from camera to sphere center
    vec3 viewDir = normalize(centerWorld - u_cameraPos);

    float d = length(centerWorld - u_cameraPos);




    // Camera-facing orthonormal basis
    vec3 right = normalize(cross(viewDir, normalize(u_invView[1].xyz)));
    vec3 up = normalize(cross(right, viewDir));

    // Construct billboard vertex
    vec3 worldPosition = centerWorld + (right * a_quadPosition.x + up * a_quadPosition.y) * billboardRadius;

    gl_Position = u_viewProjection * vec4(worldPosition, 1.0);

    v_uv = (gl_Position.xy / gl_Position.w) * 0.5 + 0.5;
}

)POLY_VTX_SHADER"