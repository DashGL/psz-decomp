// FUN_020cefb0 - readable. matched: src/arm9/FUN_020cefb0.c
/* Release a GPI peer's I/O buffers, message array, and peer structure itself. */
#include "psz_upper_v2.h"

void Gpi_FreePeer(void *unused_conn, GpiPeer *peer)
{
    GsMem_Free(peer->in_buf_data);
    peer->in_buf_data = 0;
    GsMem_Free(peer->out_buf_data);
    peer->out_buf_data = 0;
    if (peer->messages) {
        GsArray_Free(peer->messages);
        peer->messages = 0;
    }
    GsMem_Free(peer);
}
