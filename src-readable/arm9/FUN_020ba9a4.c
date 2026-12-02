// FUN_020ba9a4 - readable. matched: src/arm9/FUN_020ba9a4.c
/* Deleting destructor for a ring buffer: free backing arrays and delete the object. */
#include <psz_engine_v4.h>

RingBuf *RingBuf_Delete(RingBuf *ring)
{
    ring->vtbl = ENG4_VTBL_PTR(g_RingBufVtbl);
    if (ring->aux_buf)
        psz_delete_array(ring->aux_buf);
    psz_delete_array(ring->primary_buf);
    psz_delete(ring);
    return ring;
}
