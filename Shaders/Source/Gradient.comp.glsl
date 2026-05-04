//GLSL version to use

#version 460

//size of a workgroup for compute

layout (local_size_x = 16, local_size_y = 16) in;

//descriptor bindings for the pipeline

layout(rgba16f, set = 0, binding = 0) uniform image2D image;


bool inCircle(ivec2 texel, ivec2 center, int radius)
{
    vec2 d = vec2(texel - center);
    return dot(d, d) < float(radius * radius);
}

void main()
{
    ivec2 texelCoord = ivec2(gl_GlobalInvocationID.xy);
    ivec2 size = imageSize(image);

    if (texelCoord.x < size.x && texelCoord.y < size.y)
    {
        vec4 color = vec4(0.0, 0.0, 0.0, 1.0);

        if (gl_LocalInvocationID.x != 0 && gl_LocalInvocationID.y != 0)
        {
            color.x = float(texelCoord.x) / float(size.x);
            color.y = float(texelCoord.y) / float(size.y);
        }

        if (inCircle(texelCoord, size / 2, 100))
        {
            color = vec4(1.0, 1.0, 1.0, 1.0);
        }

        if (inCircle(texelCoord, ivec2(0, 0), 60))
        {
            color = vec4(163.0/255, 20.0/255, 163.0/255, 1.0);
        }

        imageStore(image, texelCoord, color);
    }
}