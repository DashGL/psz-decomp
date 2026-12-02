// FUN_020ba984 - readable. matched: src/arm9/FUN_020ba984.c
/* Destroy a ring buffer in place, freeing its auxiliary and primary backing arrays. */
#include <psz_engine_v4.h>

RingBuf *RingBuf_Dtor(RingBuf *ring)
{
    ring->vtbl = ENG4_VTBL_PTR(g_RingBufVtbl);
    if (ring->aux_buf)
        psz_delete_array(ring->aux_buf);
    psz_delete_array(ring->primary_buf);
    return ring;
}
