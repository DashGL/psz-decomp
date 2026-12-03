// FUN_020e8348 - readable. matched: src/arm9/FUN_020e8348.c
/* Allocate the first free matchmaking option key ID (100..253), or return 0 if full. */
#include "psz_upper_v4.h"

u32 DwcMatch_AllocOptionKeyId(void)
{
    u32 index = 0;
    do {
        if (!g_DwcMatchOptKeyTableAlt[index].used)
            return UPPER4_TO_U8(index + DWC_MATCH_OPT_KEY_BASE_ID);
        index = UPPER4_TO_U8(index + 1);
    } while (index < DWC_MATCH_OPT_KEY_COUNT);
    return 0;
}
