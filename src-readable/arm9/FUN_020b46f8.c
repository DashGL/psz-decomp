// FUN_020b46f8 - readable. matched: src/arm9/FUN_020b46f8.c
/* Forward a zone manager reset request directly to ZoneMgr_ResetState. */
#include <psz_ui_v3.h>

void ZoneMgr_ResetStateThunk(void *zone_mgr)
{
    ZoneMgr_ResetState(zone_mgr);
}
