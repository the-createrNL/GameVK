#version 460

layout(local_size_x = 16, local_size_y = 16) in;

layout(rgba16f, set = 0, binding = 0) uniform image2D image;

layout( push_constant ) uniform constants
{
    vec4 data1; // zenith color (rgb)
    vec4 data2; // horizon color (rgb)
    vec4 data3; // sun_pos (xy), sun_size (z), sun_intensity (w)
    vec4 data4; // time (x), cloud_coverage (y), cloud_sharpness (z), star_density (w)
}   PushConstants;

float hash(vec2 p)
{
    p = fract(p * vec2(123.34, 456.21));
    p += dot(p, p + 45.32);
    return fract(p.x * p.y);
}

float noise(vec2 p)
{
    vec2 i = floor(p);
    vec2 f = fract(p);
    vec2 u = f * f * (3.0 - 2.0 * f);
    float a = hash(i);
    float b = hash(i + vec2(1.0, 0.0));
    float c = hash(i + vec2(0.0, 1.0));
    float d = hash(i + vec2(1.0, 1.0));
    return mix(mix(a, b, u.x), mix(c, d, u.x), u.y);
}

float fbm(vec2 p)
{
    float value = 0.0;
    float amplitude = 0.5;
    for (int i = 0; i < 6; ++i)
    {
        value += amplitude * noise(p);
        p *= 2.02;
        amplitude *= 0.5;
    }
    return value;
}

void main()
{
    ivec2 texel_coord  = ivec2(gl_GlobalInvocationID.xy);
    ivec2 image_extent = imageSize(image);

    bool is_visible = texel_coord.x < image_extent.x && texel_coord.y < image_extent.y;
    if (!is_visible) return;

    vec2  uv             = vec2(texel_coord) / vec2(image_extent);
    float aspect         = float(image_extent.x) / float(image_extent.y);

    vec3  zenith_color   = PushConstants.data1.rgb;
    vec3  horizon_color  = PushConstants.data2.rgb;
    vec2  sun_pos        = PushConstants.data3.xy;
    float sun_size       = PushConstants.data3.z;
    float sun_intensity  = PushConstants.data3.w;
    float time           = PushConstants.data4.x;
    float cloud_coverage = PushConstants.data4.y;
    float cloud_sharpness = max(PushConstants.data4.z, 0.001);
    float star_density   = PushConstants.data4.w;

    // --- Sky gradient (zenith at top, horizon at bottom) ---
    float horizon_blend = pow(uv.y, 0.5);
    vec3  sky = mix(zenith_color, horizon_color, horizon_blend);

    // --- Stars: hash-based, fade toward horizon ---
    vec2  star_cell  = floor(uv * vec2(aspect * 200.0, 200.0));
    float star_field = hash(star_cell);
    float stars      = smoothstep(0.995, 1.0, star_field) * star_density;
    stars           *= 1.0 - uv.y;
    sky             += vec3(stars);

    // --- Sun: disk + soft glow + wide halo ---
    vec2  sun_offset = (uv - sun_pos) * vec2(aspect, 1.0);
    float sun_dist   = length(sun_offset);
    float sun_disk   = smoothstep(sun_size, sun_size * 0.85, sun_dist);
    float sun_glow   = exp(-sun_dist * 8.0)  * 0.6;
    float sun_halo   = exp(-sun_dist * 2.0)  * 0.18;
    vec3  sun_tint   = vec3(1.0, 0.92, 0.75);
    sky += sun_tint * (sun_disk + sun_glow + sun_halo) * sun_intensity;

    // --- Clouds: warped fbm, threshold for coverage ---
    vec2  cloud_uv    = uv * vec2(3.0 * aspect, 1.5) + vec2(time * 0.05, 0.0);
    float warp        = fbm(cloud_uv);
    float cloud_noise = fbm(cloud_uv + vec2(warp) * 0.5);

    float threshold = 1.0 - cloud_coverage;
    float clouds    = smoothstep(threshold, threshold + cloud_sharpness, cloud_noise);
    clouds *= smoothstep(0.0, 0.25, uv.y) * smoothstep(1.0, 0.55, uv.y);

    vec3 cloud_lit    = vec3(1.0, 0.97, 0.92);
    vec3 cloud_shadow = vec3(0.35, 0.40, 0.50);
    vec3 cloud_color  = mix(cloud_shadow, cloud_lit, cloud_noise);
    sky = mix(sky, cloud_color, clouds * 0.9);

    imageStore(image, texel_coord, vec4(sky, 1.0));
}