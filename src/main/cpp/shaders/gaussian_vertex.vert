#version 450

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 color;
layout(location = 2) in vec3 scale;
layout(location = 3) in vec4 rotation;

layout(binding = 0) uniform UniformBufferObject {
    mat4 view;
    mat4 proj;
    vec4 viewport;
    vec4 focal;
} ubo;

layout(location = 0) out vec3 fragColor;
layout(location = 1) out vec3 fragScale;
layout(location = 2) out vec4 fragRotation;
layout(location = 3) out vec3 fragPosition;

void main() {
    // Pass through data to fragment shader
    fragColor = color;
    fragScale = scale;
    fragRotation = rotation;
    fragPosition = position;
    
    // For point rendering, we'll use the position as-is
    // The actual quad expansion happens in the geometry shader
    gl_Position = ubo.proj * ubo.view * vec4(position, 1.0);
    gl_PointSize = 1.0; // Will be calculated in geometry shader
}
