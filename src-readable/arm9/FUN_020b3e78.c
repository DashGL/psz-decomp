// FUN_020b3e78 - readable. matched: src/arm9/FUN_020b3e78.c
/* Set the global zone manager pending_flag to 1. */
#include <psz_shop_ui.h>

void ZoneMgr_MarkPending(void)
{
    g_ZoneMgrGlobalWords.pending_flag = 1;
}
