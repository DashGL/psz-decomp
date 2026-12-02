// FUN_02073664 - readable. matched: src/arm9/FUN_02073664.c
/* Clear all global ZoneCard slots and select full-table sync mode. */
#include <psz_action_ui.h>

void ZoneCard_ResetModeFull(void)
{
    ZoneCard_ResetAll();
    g_ZoneCardSyncMode2[0].sync_mode = ZONECARD_SYNC_MODE_FULL;
}
