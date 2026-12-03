// FUN_020bab0c - readable. matched: src/arm9/FUN_020bab0c.c
/* Read the next length-prefixed record from a circular ring buffer, linearizing wrap-around copies. */
#include "psz_upper_v7.h"

void *RingBuf_ReadNextRecord(UpperRingBuffer *ring)
{
    s32 avail_bytes = RingBuf_GetReadableBytes(ring);
    if (avail_bytes > 0) {
        s32 read_off = ring->read_pos;
        u8 *ring_data = ring->data;
        s32 rec_len = 4 * ring_data[read_off];
        if (rec_len <= avail_bytes) {
            s32 tail_bytes;
            if (rec_len <= 0) {
                ring->error_flag = 1;
                return 0;
            }
            tail_bytes = ring->capacity - read_off;
            if (tail_bytes >= rec_len) {
                ring->read_pos = read_off + rec_len;
                if (ring->read_pos >= ring->capacity)
                    ring->read_pos = 0;
                return ring_data + read_off;
            }
            if (tail_bytes > 0)
                MI_CpuCopy8(ring_data + read_off, ring->scratch_buf, tail_bytes);
            rec_len -= tail_bytes;
            if (rec_len > 0)
                MI_CpuCopy8(ring->data, ring->scratch_buf + tail_bytes, rec_len);
            ring->read_pos = rec_len;
            return ring->scratch_buf;
        }
    }
    return 0;
}
