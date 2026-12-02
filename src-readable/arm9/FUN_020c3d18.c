// FUN_020c3d18 - readable. matched: src/arm9/FUN_020c3d18.c
/* Deleting destructor for ZARCArchive restoring its vtable, closing, and freeing memory. */
#include <psz_engine_v2.h>

ZARCArchive *ZARC_Delete(ZARCArchive *zarc)
{
    zarc->vtable = g_ZarcVtable;
    ZarcBase_Close(zarc);
    psz_delete(zarc);
    return zarc;
}
