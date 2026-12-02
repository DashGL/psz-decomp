// FUN_020baab4 - readable. matched: src/arm9/FUN_020baab4.c
/* Drain as many complete 4-byte-framed packets as fit within max_bytes from a RingBuffer. */
#include <psz_engine.h>

s32 RingBuf_PopPackets(RingBuffer *rb, void *dst, s32 max_bytes)
{
    s32 copied = 0;
    s32 avail = RingBuf_GetUsedBytes(rb);
    s32 cursor;

    if (avail > max_bytes)
        avail = max_bytes;
    cursor = rb->read_pos;
    while (avail > 0) {
        s32 pkt_len;

        cursor %= rb->capacity;
        pkt_len = RINGBUF_PKT_WORD_SIZE * rb->data[cursor];
        if (pkt_len <= 0 || pkt_len > avail)
            break;
        copied += pkt_len;
        avail -= pkt_len;
        cursor += pkt_len;
    }
    if (copied > 0)
        return RingBuf_ReadRaw(rb, dst, copied);
    return 0;
}
