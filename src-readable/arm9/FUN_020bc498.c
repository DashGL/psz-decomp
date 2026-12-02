// FUN_020bc498 - readable. matched: src/arm9/FUN_020bc498.c
/* Decompress an LZ77-packed NARC payload into a 32-byte-aligned buffer, flush
 * data cache, and mount the archive via NNS_FndMountArchive. */
#include <psz_core.h>

int NARC_DecompressAndMount(NARCArchive *arc, const u8 *lz_buf)
{
    u32 raw_size;
    void *dst;

    if (arc->state == NARC_STATE_MOUNTED)
        return 0;
    raw_size = LZ77_GetUncompressedSize(lz_buf);
    NARC_AllocBuffer(arc, raw_size, 32);
    dst = arc->data_buf;
    if (!dst)
        return 0;
    MI_UncompressLZ8(lz_buf, dst);
    DC_FlushRange(arc->data_buf, raw_size);
    return NARC_Mount(arc, arc->data_buf);
}
