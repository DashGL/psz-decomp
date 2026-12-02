// FUN_0209ce58 - readable. matched: src/arm9/FUN_0209ce58.c
/* Return the hard-mode table index matching an identifier, zero if absent, or -1 when inactive. */
#include <psz_ui_v3.h>

s32 HardModeTable_FindIndex(u32 target_id)
{
    if (LocalPlayer_IsHardMode(g_GameLinkConfig)) {
        s32 entry_idx;

        for (entry_idx = 0; entry_idx < HARD_MODE_TABLE_COUNT; entry_idx++)
            if (g_HardModeIdTable[entry_idx] == target_id)
                return entry_idx;
        return 0;
    }
    return HARD_MODE_TABLE_INACTIVE;
}
