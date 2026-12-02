// FUN_020bc2dc - readable. matched: src/arm9/FUN_020bc2dc.c
/* Construct a NARC archive handle with its mount prefix and optional custom heap. */
#include <psz_engine_v4.h>

NARCArchive *NARC_Ctor(NARCArchive *arc, const char *mount_name, void *heap)
{
    arc->vtable = ENG4_TO_PTR(g_NarcArchiveVtbl);
    arc->state = NARC_STATE_IDLE;
    arc->data_buf = 0;
    ENG4_CLEAR_OBJ_BYTES(arc->mount_name, 4);
    arc->compressed_buf = 0;
    arc->heap = heap;
    arc->owns_buf = 1;
    ENG4_STRNCPY(arc->mount_name, mount_name, 4);
    arc->mount_name[3] = 0;
    return arc;
}
