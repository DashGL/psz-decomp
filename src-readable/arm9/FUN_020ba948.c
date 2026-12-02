// FUN_020ba948 - readable. matched: src/arm9/FUN_020ba948.c
/* Construct a ring buffer with a 32-byte aligned primary buffer and optional aux buffer. */
#include <psz_engine_v4.h>

RingBuf *RingBuf_Ctor(RingBuf *ring, s32 capacity, s32 aux_capacity)
{
    ring->vtbl = ENG4_VTBL_PTR(g_RingBufVtbl);
    ring->capacity = capacity;
    ring->read_pos = 0;
    ring->write_pos = 0;
    ring->used_bytes = 0;
    ring->aux_buf = 0;
    ring->aux_capacity = aux_capacity;
    ring->overflow_flag = 0;
    ring->primary_buf = psz_new_aligned(capacity, HEAP_RINGBUF_ALIGN);
    if (aux_capacity > 0)
        ring->aux_buf = psz_new_aligned(aux_capacity, HEAP_RINGBUF_ALIGN);
    return ring;
}
