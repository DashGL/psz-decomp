// FUN_020bc360 - readable. matched: src/arm9/FUN_020bc360.c
/* Deleting destructor for a NARC archive: unmount, release buffers, and delete the object. */
#include <psz_engine_v4.h>

NARCArchive *NARC_Delete(NARCArchive *arc)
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
    psz_delete(arc);
    return arc;
}
