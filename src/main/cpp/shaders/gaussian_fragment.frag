#version 450

layout(location = 0) in vec3 color;
layout(location = 1) in vec2 uv;
layout(location = 2) in vec3 worldPos;
layout(location = 3) in vec3 scale;
layout(location = 4) in vec4 rotation;

layout(binding = 0) uniform UniformBufferObject {
    mat4 view;
    mat4 proj;
    vec4 viewport;
    vec4 focal;
} ubo;

layout(location = 0) out vec4 fragColor;

// Convert quaternion to rotation matrix
mat3 quatToMat3(vec4 q) {
    float x = q.x, y = q.y, z = q.z, w = q.w;
    return mat3(
        1.0 - 2.0 * (y*y + z*z), 2.0 * (x*y - w*z), 2.0 * (x*z + w*y),
        2.0 * (x*y + w*z), 1.0 - 2.0 * (x*x + z*z), 2.0 * (y*z - w*x),
        2.0 * (x*z - w*y), 2.0 * (y*z + w*x), 1.0 - 2.0 * (x*x + y*y)
    );
}

// 2D Gaussian function
float gaussian2D(vec2 pos, vec2 mean, mat2 cov) {
    vec2 diff = pos - mean;
    mat2 invCov = inverse(cov);
    float det = determinant(cov);
    
    if (det <= 0.0) return 0.0;
    
    float exponent = -0.5 * dot(diff, invCov * diff);
    return exp(exponent) / sqrt(2.0 * 3.14159 * det);
}

void main() {
    // Convert quaternion to rotation matrix
    mat3 R = quatToMat3(rotation);
    
    // Create scaling matrix
    mat3 S = mat3(scale.x, 0.0, 0.0,
                  0.0, scale.y, 0.0,
                  0.0, 0.0, scale.z);
    
    // Combined transformation matrix
    mat3 M = R * S;
    
    // Extract 2D covariance matrix from 3D transformation
    mat2 cov2D = mat2(
        M[0][0], M[0][1],
        M[1][0], M[1][1]
    );
    
    // Calculate Gaussian weight
    vec2 center = vec2(0.5, 0.5);
    float weight = gaussian2D(uv, center, cov2D);
    
    // Apply opacity (assuming it's encoded in the alpha channel of color)
    float opacity = 1.0; // You might want to add opacity as a separate attribute
    
    // Calculate final color
    vec3 finalColor = color * weight;
    float finalAlpha = weight * opacity;
    
    // Output final color
    fragColor = vec4(finalColor, finalAlpha);
}
