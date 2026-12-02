// FUN_020baa54 - readable. matched: src/arm9/FUN_020baa54.c
/* Read up to max_len available bytes from a circular ring buffer, handling wrap-around. */
#include <psz_engine_v2.h>

s32 NetRing_ReadWrap(NetRingBuf *ring, u8 *dst_buf, s32 max_len)
{
    s32 read_len;
    s32 remain;

    ring->last_read_pos = ring->read_pos;
    read_len = NetRing_GetAvailable(ring);
    if (read_len > 0) {
        if (read_len > max_len)
            read_len = max_len;
        remain = read_len;
        max_len = ring->capacity - ring->read_pos;
        if (read_len > max_len) {
            if (max_len > 0) {
                MI_CpuCopy8(ring->data + ring->read_pos, dst_buf, max_len);
                remain = read_len - max_len;
                dst_buf += max_len;
            }
            ring->read_pos = 0;
        }
        if (remain > 0) {
            MI_CpuCopy8(ring->data + ring->read_pos, dst_buf, remain);
            ring->read_pos += remain;
        }
    }
    return read_len;
}
