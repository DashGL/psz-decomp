// FUN_02096b70 - readable. matched: src/arm9/FUN_02096b70.c
/* Resolve an NPC actor ID to its formation slot and compute its rotated world formation position. */
#include <psz_ui_v4.h>

void NpcPartyMgr_CalcFormationPosById(NpcPartyMgr *mgr, VecFx32 *out_pos, s32 actor_id, const VecFx32 *origin, u16 yaw)
{
    s32 slot_idx = NpcPartyMgr_ResolveActorSlot(mgr, actor_id);

    NpcPartyMgr_CalcFormationPos(mgr, out_pos, slot_idx, origin, yaw);
}
