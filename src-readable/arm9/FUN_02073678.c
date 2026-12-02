// FUN_02073678 - readable. matched: src/arm9/FUN_02073678.c
/* Reset ZoneCard sync mode to idle and clear headers on all four global ZoneCard entries. */
#include <psz_action_ui.h>

void ZoneCard_ResetAll(void)
{
    int slot_idx;

    g_ZoneCardSyncReset[0].sync_mode = ZONECARD_SYNC_MODE_NONE;
    for (slot_idx = 0; slot_idx < NET_PARTY_MAX_SLOTS; slot_idx++)
        ZoneCard_ClearHeaders(&g_ZoneCardTableReset[slot_idx]);
}
