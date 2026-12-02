// FUN_020b3e10 - readable. matched: src/arm9/FUN_020b3e10.c
/* Save active drop-item positions into the 50-slot zone table, destroy them, and release the manager effect. */
#include <psz_ui_v3.h>

void ZoneMgr_SavePositionsAndRelease(ZoneMgrObj *mgr)
{
    s32 entry_idx;

    for (entry_idx = 0; entry_idx < ZONE_TABLE_ENTRY_COUNT; entry_idx++) {
        ZoneTableEntry *entry = &g_ZoneTableData[entry_idx];
        DropItemFxObj *drop_fx = entry->drop_fx;

        if (drop_fx) {
            DropEffectInstance *fx_inst = drop_fx->effect;

            if (fx_inst)
                entry->saved_pos = fx_inst->position;
            VirtualObj_InvokeDtor(entry->drop_fx);
            entry->drop_fx = 0;
        }
    }
    if (mgr->main_effect) {
        ActorEffect_Release(mgr->main_effect);
        mgr->main_effect = 0;
    }
}
