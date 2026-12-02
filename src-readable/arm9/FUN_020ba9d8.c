// FUN_020ba9d8 - readable. matched: src/arm9/FUN_020ba9d8.c
/* Append bytes into a circular ring buffer, wrapping across the buffer end when needed. */
#include <psz_engine_v5.h>

s32 RingBuf_Write(RingBuf *ring, u8 *src_bytes, s32 byte_count)
{
    s32 used_bytes;
    s32 cur_off;
    s32 tail_space;

    if (byte_count <= 0)
        return 1;
    used_bytes = RingBuf_GetUsedBytes(ring);
    if (byte_count > ENG5_VOLATILE_READ_S32(ring->capacity) - used_bytes)
        return 0;
    cur_off = ring->write_off;
    tail_space = ring->capacity - cur_off;
    if (byte_count < tail_space) {
        MI_CpuCopy8(src_bytes, ring->data + cur_off, byte_count);
        ring->write_off += byte_count;
    } else {
        if (tail_space > 0) {
            MI_CpuCopy8(src_bytes, ring->data + cur_off, tail_space);
            byte_count -= tail_space;
        }
        ring->write_off = 0;
        if (byte_count > 0) {
            MI_CpuCopy8(src_bytes + tail_space, ring->data, byte_count);
            ring->write_off = byte_count;
        }
    }
    return 1;
}
