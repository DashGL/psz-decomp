// FUN_020bc7c4 - readable. matched: src/arm9/FUN_020bc7c4.c
/* Release an owned navigation triangle buffer if not borrowed. */
#include <psz_engine_v4.h>

NavBufHeader *NavBuf_ReleaseTriangles(NavBufHeader *buf)
{
    if (!buf->borrowed && buf->data)
        psz_free_block(buf->data);
    return buf;
}
