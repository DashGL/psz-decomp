// FUN_020e8374 - readable. matched: src/arm9/FUN_020e8374.c
/* Free all allocated matchmaking option key values and zero the option key table. */
#include "psz_upper_v4.h"

void DwcMatch_FreeAllOptionKeys(void)
{
    s32 index;
    for (index = 0; index < DWC_MATCH_OPT_KEY_COUNT; index++)
        if (g_DwcMatchOptKeyTable[index].value)
            DwcMem_Free(DWC_MEM_TYPE_MATCH_OPT, g_DwcMatchOptKeyTable[index].value, 0);
    UPPER4_CPU_CLEAR32(0, g_DwcMatchOptKeyTable, DWC_MATCH_OPT_TABLE_BYTES);
}
