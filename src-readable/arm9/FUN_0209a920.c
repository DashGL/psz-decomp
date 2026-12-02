// FUN_0209a920 - readable. matched: src/arm9/FUN_0209a920.c
/* Resolve the three sub-tables from the mounted loot NARC archive, initialize drop tables, and advance state. */
#include <psz_ui_v6.h>

void LootDropMgr_ActivateLoadedTables(LootDropMgrObj *mgr)
{
    if (mgr->narc->state == LOOT_NARC_STATE_MOUNTED) {
        mgr->table_a = UiV6_RelResolveTable(NARC_GetFileByIndex(mgr->narc, 0));
        mgr->table_b = UiV6_RelResolveTable(NARC_GetFileByIndex(mgr->narc, 1));
        mgr->table_c = UiV6_RelResolveTable(NARC_GetFileByIndex(mgr->narc, 2));
        if (mgr->table_a && mgr->table_b) {
            if (UIV6_TO_S32(mgr->seed_byte) % LOOT_RARE_SEED_MOD == 0)
                UiV6_LootDropOnRareSeed();
            UiV6_LootDropInitMainTables(mgr);
        }
        if (mgr->table_c) {
            mgr->seed_byte = (UIV6_TO_S32(mgr->seed_byte) % LOOT_TABLE_SEED_MOD) >> 3;
            UiV6_LootDropInitBonusTable(mgr);
        }
        UiV6_LootDropReleaseNarc(mgr);
        mgr->mgr_state = LOOT_MGR_STATE_ACTIVE;
    }
}
