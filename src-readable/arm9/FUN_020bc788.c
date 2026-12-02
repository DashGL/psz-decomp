// FUN_020bc788 - readable. matched: src/arm9/FUN_020bc788.c
/* Release an owned navigation vertex buffer if not borrowed. */
#include <psz_engine_v4.h>

NavBufHeader *NavBuf_ReleaseVertices(NavBufHeader *buf)
{
    if (!buf->borrowed && buf->data)
        psz_free_block(buf->data);
    return buf;
}
