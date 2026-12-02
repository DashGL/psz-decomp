// FUN_0209a8dc - readable. matched: src/arm9/FUN_0209a8dc.c
/* Step the active global loot drop manager according to its current loading or ready state. */
#include <psz_ui_v5.h>

void LootDropMgr_UpdateActive(void)
{
    LootDropMgr *mgr = g_LootDropMgr;

    if (mgr) {
        switch (mgr->state) {
        case LOOT_MGR_STATE_IDLE:
            break;
        case LOOT_MGR_STATE_LOAD:
            LootDropMgr_TickLoad(mgr);
            break;
        case LOOT_MGR_STATE_READY:
            LootDropMgr_TickReady(mgr);
            break;
        default:
            break;
        }
    }
}
