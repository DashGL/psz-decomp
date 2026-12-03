// FUN_02027564 - readable. matched: src/arm9/FUN_02027564.c
/* Copy up to max_bytes from a two-segment send ring descriptor into dst_buf and advance cursors. */
#include "psz_nns_arm_v3.h"

s32 SOCLi_CopyRingToLinear(u8 *dst_buf, s32 max_bytes, SoclRingCopyDesc *ring)
{
    s32 seg1 = ring->seg1_len;
    s32 seg2 = ring->seg2_len;

    if (seg1 > max_bytes) {
        seg1 = max_bytes;
        seg2 = 0;
    } else if (seg2 > max_bytes - seg1)
        seg2 = max_bytes - seg1;
    if (seg1 > 0) {
        MI_CpuCopy8(ring->seg1_ptr, dst_buf, NNS3_U32(seg1));
        ring->seg1_ptr += seg1;
        ring->seg1_len -= seg1;
    }
    if (seg2 > 0) {
        MI_CpuCopy8(ring->seg2_ptr, dst_buf + seg1, NNS3_U32(seg2));
        ring->seg2_ptr += seg2;
        ring->seg2_len -= seg2;
    }
    return seg1 + seg2;
}
