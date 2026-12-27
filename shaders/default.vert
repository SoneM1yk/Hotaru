#version 450

layout(location = 0) in vec3 position;

layout(set = 0, binding = 0) uniform CameraBlock {
    mat4 view;
    mat4 proj;
} camera;

layout(set = 1, binding = 0) uniform ObjectBlock {
    mat4 model;
} object;

void main()
{
    gl_Position = camera.proj * camera.view *
        object.model * vec4(position, 1.0);
}
