// FUN_020a6750 - readable. matched: src/arm9/FUN_020a6750.c
/* Initialize all 20 contiguous 772-byte HUD stamp entries and return the array base. */
#include <psz_hud_sys.h>

HudStampEntry *HudStampArray_InitAll(HudStampEntry *entries)
{
    HudStampEntry *cursor = entries;

    do {
        HudStampEntry_Init(cursor);
        cursor++;
    } while (cursor < entries + HUD_STAMP_ARRAY_COUNT);
    return entries;
}
