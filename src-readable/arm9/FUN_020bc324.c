// FUN_020bc324 - readable. matched: src/arm9/FUN_020bc324.c
/* Destroy a NARC archive in place: unmount if mounted, cancel async I/O, and release buffers. */
#include <psz_engine_v4.h>

NARCArchive *NARC_Dtor(NARCArchive *arc)
{
    arc->vtable = ENG4_TO_PTR(g_NarcArchiveVtbl);
    if (arc->state == NARC_STATE_MOUNTED)
        NNS_FndUnmountArchive(arc->fs_archive);
    AsyncFileMgr_CancelByTarget(arc);
    NARC_FreeBuffer(arc);
    if (arc->compressed_buf) {
        psz_delete_array(arc->compressed_buf);
        arc->compressed_buf = 0;
    }
    arc->state = NARC_STATE_CLOSED;
    return arc;
}
