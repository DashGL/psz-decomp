// FUN_020c3d04 - readable. matched: src/arm9/FUN_020c3d04.c
/* Non-deleting destructor for ZARCArchive restoring its vtable and closing the handle. */
#include <psz_engine_v2.h>

ZARCArchive *ZARC_Dtor(ZARCArchive *zarc)
{
    zarc->vtable = g_ZarcVtable;
    ZarcBase_Close(zarc);
    return zarc;
}
