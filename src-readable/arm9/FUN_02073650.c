// FUN_02073650 - readable. matched: src/arm9/FUN_02073650.c
/* Clear all global ZoneCard slots and select local-only sync mode. */
#include <psz_action_ui.h>

void ZoneCard_ResetModeLocal(void)
{
    ZoneCard_ResetAll();
    g_ZoneCardSyncMode1[0].sync_mode = ZONECARD_SYNC_MODE_LOCAL;
}
