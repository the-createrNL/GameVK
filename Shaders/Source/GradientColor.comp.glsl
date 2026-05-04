#version 460

layout(local_size_x = 16, local_size_y = 16) in;

layout(rgba16f, set = 0, binding = 0) uniform image2D image;

layout( push_constant ) uniform constants
{
    vec4 data1;
    vec4 data2;
    vec4 data3;
    vec4 data4;
}   PushConstants;

void main()
{
    ivec2 texel_coord   = ivec2(gl_GlobalInvocationID.xy);
    ivec2 image_extent  = ivec2(imageSize(image));

    vec4 top_color      = PushConstants.data1;
    vec4 buttum_color   = PushConstants.data2;

    bool is_visible     = texel_coord.x < image_extent.x && texel_coord.y < image_extent.y;
    if(is_visible)
    {
        float blend = float(texel_coord.y) / image_extent.y;

        vec4 pixel_color = mix(top_color, buttum_color, blend);
        imageStore(image, texel_coord, pixel_color);
    }
}
