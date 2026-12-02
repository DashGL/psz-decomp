// FUN_020c3d34 - readable. matched: src/arm9/FUN_020c3d34.c
/* Return the unpacked (or raw, if uncompressed) byte size of ZARC entry index, or -1. */
#include <psz_core.h>

s32 ZARC_GetEntrySize(void *zarc, u32 index)
{
    ZarcEntry entry;
    s32 result;

    if (ZARC_FindEntry(zarc, &entry, index)) {
        if (entry.unpacked_size)
            result = entry.unpacked_size;
        else
            result = entry.raw_size;
    } else
        result = -1;
    return result;
}
