// FUN_020b45d4 - readable. matched: src/arm9/FUN_020b45d4.c
/* Clear the global zone manager active_slot pointer. */
#include <psz_shop_ui.h>

void ZoneMgr_ClearActiveSlot(void)
{
    g_ZoneMgrGlobalWords.active_slot = 0;
}
