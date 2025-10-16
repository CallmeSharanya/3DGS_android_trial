#version 450

layout(points) in;
layout(triangle_strip, max_vertices = 4) out;

layout(location = 0) in vec3 fragColor[];
layout(location = 1) in vec3 fragScale[];
layout(location = 2) in vec4 fragRotation[];
layout(location = 3) in vec3 fragPosition[];

layout(binding = 0) uniform UniformBufferObject {
    mat4 view;
    mat4 proj;
    vec4 viewport;
    vec4 focal;
} ubo;

layout(location = 0) out vec3 color;
layout(location = 1) out vec2 uv;
layout(location = 2) out vec3 worldPos;
layout(location = 3) out vec3 scale;
layout(location = 4) out vec4 rotation;

// Convert quaternion to rotation matrix
mat3 quatToMat3(vec4 q) {
    float x = q.x, y = q.y, z = q.z, w = q.w;
    return mat3(
        1.0 - 2.0 * (y*y + z*z), 2.0 * (x*y - w*z), 2.0 * (x*z + w*y),
        2.0 * (x*y + w*z), 1.0 - 2.0 * (x*x + z*z), 2.0 * (y*z - w*x),
        2.0 * (x*z - w*y), 2.0 * (y*z + w*x), 1.0 - 2.0 * (x*x + y*y)
    );
}

void main() {
    vec3 pos = fragPosition[0];
    vec3 scale = fragScale[0];
    vec4 rot = fragRotation[0];
    vec3 color = fragColor[0];
    
    // Convert quaternion to rotation matrix
    mat3 R = quatToMat3(rot);
    
    // Create scaling matrix
    mat3 S = mat3(scale.x, 0.0, 0.0,
                  0.0, scale.y, 0.0,
                  0.0, 0.0, scale.z);
    
    // Combined transformation matrix
    mat3 M = R * S;
    
    // Create quad vertices in local space
    vec3 quad[4] = vec3[4](
        vec3(-1.0, -1.0, 0.0),
        vec3( 1.0, -1.0, 0.0),
        vec3(-1.0,  1.0, 0.0),
        vec3( 1.0,  1.0, 0.0)
    );
    
    // Transform quad vertices
    for (int i = 0; i < 4; i++) {
        vec3 transformedPos = pos + M * quad[i];
        gl_Position = ubo.proj * ubo.view * vec4(transformedPos, 1.0);
        
        // Pass data to fragment shader
        color = fragColor[0];
        uv = quad[i].xy * 0.5 + 0.5; // Convert to [0,1] range
        worldPos = transformedPos;
        scale = fragScale[0];
        rotation = fragRotation[0];
        
        EmitVertex();
    }
    
    EndPrimitive();
}
