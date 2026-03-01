#version 460 core
layout(local_size_x = 16, local_size_y = 16, local_size_z = 1) in;
layout(std430, binding = 0) buffer info
{
    uint flags;
};
uniform sampler2D texture;
shared uint group_flags;
void main()
{
    ivec2 pos = ivec2(gl_GlobalInvocationID.xy);
    int width = 800;
    int height = 800;
    if (gl_LocalInvocationID.x == 0 && gl_LocalInvocationID.y == 0) group_flags = 0;
    vec4 FragColor = texelFetch(texture, pos, 0);
    if (FragColor.x > 0.5f)
    {
        if (pos.x >= width - 2 && (flags & 0x01) == 0) atomicOr(group_flags, 0x00000001);
        else if (pos.x <= 2  && ((flags >> 8) & 0x01) == 0) atomicOr(group_flags, 0x00000100);
        else if (pos.y >= height - 2 && ((flags >> 16) & 0x01) == 0) atomicOr(group_flags, 0x00010000);
        else if (pos.y <= 2 && ((flags >> 24) & 0x01) == 0) atomicOr(group_flags, 0x01000000);
    }
    barrier();
    if (gl_LocalInvocationID.x == 0 && gl_LocalInvocationID.y == 0)
        atomicOr(flags, group_flags);
}


