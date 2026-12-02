// FUN_0204e944 - readable. matched: src/arm9/FUN_0204e944.c
/* Fetch a stage object's root position or collider slot center into the output vector. */
#include <psz_stage_v3.h>

s32 BattleObject_GetSlotPos(VecFx32 *out_pos, s32 entity_id, s32 slot_idx)
{
    s32 found = 0;
    if (EntityId_IsObjectV3(entity_id)) {
        void *slot_entry = PartyActorMgr_GetSlotV3(g_PartyActorMgrV3, entity_id);
        if (slot_entry) {
            BattleObjectActorV3 *obj = PartyActorMgr_ResolveObjV3(slot_entry);
            if (obj) {
                if (slot_idx == 0) {
                    *out_pos = obj->root_pos;
                    found = 1;
                } else
                    found = ColliderList_GetSlotCenterV3(obj, slot_idx, out_pos);
            }
        }
    }
    return found;
}
