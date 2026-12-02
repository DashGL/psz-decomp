// FUN_0208e78c - readable. matched: src/arm9/FUN_0208e78c.c
/* Copy three pointed u32 components into an output vector and return the destination pointer. */
#include <psz_net.h>

u32 *Vec3_CopyFromPtrs(u32 *dst_vec, u32 *src_x, u32 *src_y, u32 *src_z)
{
    dst_vec[0] = *src_x;
    dst_vec[1] = *src_y;
    dst_vec[2] = *src_z;
    return dst_vec;
}
