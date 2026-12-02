// FUN_020bc474 - readable. matched: src/arm9/FUN_020bc474.c
/* Async NARC completion callback: decompress compressed_buf if present, else mount data_buf. */
#include <psz_core.h>

void NARC_OnAsyncDone(NARCArchive *arc)
{
    u8 *lz_buf = arc->compressed_buf;

    if (lz_buf) {
        NARC_DecompressAndMount(arc, lz_buf);
        psz_delete_array(arc->compressed_buf);
        arc->compressed_buf = 0;
    } else
        NARC_Mount(arc, arc->data_buf);
}
