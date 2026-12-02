// FUN_02096b18 - readable. matched: src/arm9/FUN_02096b18.c
/* Compute an NPC's world-space formation position by rotating its formation offset by leader yaw. */
#include <psz_ui_v4.h>

void NpcPartyMgr_CalcFormationPos(NpcPartyMgr *mgr, VecFx32 *out_pos, s32 formation_slot, const VecFx32 *origin, u16 yaw)
{
    s32 formation_idx = NpcPartyMgr_GetFormationIdx(mgr, formation_slot);
    VecFx32 world_pos, local_off;

    local_off = *NpcDataTable_GetFormationOffset(NpcDataTable_GetInstance(), formation_idx);
    VecFx32_RotateYaw(&local_off, yaw);
    world_pos.x = origin->x + local_off.x;
    world_pos.y = origin->y + local_off.y;
    world_pos.z = origin->z + local_off.z;
    *out_pos = world_pos;
}
