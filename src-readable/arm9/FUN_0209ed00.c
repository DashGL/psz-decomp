// FUN_0209ed00 - readable. matched: src/arm9/FUN_0209ed00.c
/* Insert a world-FX key and payload into the first vacant slot of the slot manager. */
#include <psz_ui_v3.h>

void WorldFxSlotMgr_InsertSlot(WorldFxSlotMgr *mgr, const WorldFxSlotKey *key, u32 payload)
{
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < WORLD_FX_SLOT_COUNT; slot_idx++) {
        if (!WorldFxSlotKey_IsValid(&mgr->slots[slot_idx])) {
            WorldFxKey_Copy(&mgr->slots[slot_idx].key, key);
            mgr->slots[slot_idx].payload = payload;
            break;
        }
    }
}
