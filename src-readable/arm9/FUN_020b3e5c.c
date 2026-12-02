// FUN_020b3e5c - readable. matched: src/arm9/FUN_020b3e5c.c
/* Flush pending zone state through ZoneMgr_FlushInternal when pending_flag is set. */
#include <psz_shop_ui.h>

void ZoneMgr_FlushPending(void *ctx)
{
    if (g_ZoneMgrState.pending_flag) {
        ZoneMgr_FlushInternal(ctx);
        g_ZoneMgrState.pending_flag = 0;
    }
}
