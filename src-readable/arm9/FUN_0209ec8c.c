// FUN_0209ec8c - readable. matched: src/arm9/FUN_0209ec8c.c
/* Destroy the owned WorldFxSlotMgr and clear the global singleton pointer when they match. */
#include <psz_net_ext.h>

extern WorldFxSlotMgrExt *g_ActiveWorldFxSlotMgr;

s32 WorldFxSlotMgr_DestroyIfActive(WorldFxSlotOwner *owner)
{
    WorldFxSlotMgrExt *slot_mgr = owner->slot_mgr;

    if (g_ActiveWorldFxSlotMgr == slot_mgr) {
        if (slot_mgr) {
            if (slot_mgr) {
                WorldFxSlotMgr_Dtor(slot_mgr);
                psz_delete(slot_mgr);
            }
            owner->slot_mgr = 0;
        }
        g_ActiveWorldFxSlotMgr = 0;
        return 1;
    }
    return 0;
}
