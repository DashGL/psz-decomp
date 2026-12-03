// FUN_020403f0 - readable. matched: src/arm9/FUN_020403f0.c
/* Populate the 4 party spawn slots from the origin and optionally spread them in a 4-way diamond formation. */
#define G9_SELF_020403F0
#include "psz_game_v9.h"

void PartySpawnMgr_BuildFormation(G9PartySpawnMgr *mgr)
{
    VecFx32 fallback_pos, fwd_vec, delta_0, dir_0, delta_1, dir_1;
    VecFx32 delta_2, dir_2, delta_3, dir_3;
    u16 fallback_yaw;
    if (!mgr->has_origin) {
        G9SpawnMgr_GetFallbackPos(mgr, &fallback_pos, &fallback_yaw);
        G9SpawnMgr_SetOrigin(mgr, &fallback_pos, fallback_yaw, 0);
    }
    {
        u32 slot_idx;
        for (slot_idx = 0; slot_idx < G9_FORMATION_SLOTS; slot_idx++) {
            mgr->slots[slot_idx].pos = mgr->origin_pos;
            mgr->slots[slot_idx].yaw = mgr->origin_yaw;
            mgr->slots[slot_idx].valid_flag = mgr->has_origin;
        }
    }
    if (mgr->spread_enabled) {
        u16 base_yaw;
        if (!(g_G9FormationInitFlags & G9_FORMATION_FLAG_INIT)) {
            g_G9FormationUnitZWrite.x = 0;
            g_G9FormationUnitZWrite.y = 0;
            g_G9FormationUnitZWrite.z = FX32_ONE;
            g_G9FormationInitFlags |= G9_FORMATION_FLAG_INIT;
        }
        base_yaw = mgr->origin_yaw;
        fwd_vec = g_G9FormationUnitZRead;
        G9Vec3_RotateY(&fwd_vec, base_yaw);

        dir_0 = g_G9FormationUnitZRead;
        G9Vec3_RotateY(&dir_0, base_yaw);
        G9Vec3_SubDelta(&delta_0, &fwd_vec, &dir_0);
        G9Vec3_AddInPlace(&mgr->slots[0].pos, &delta_0);

        dir_1 = g_G9FormationUnitZRead;
        G9Vec3_RotateY(&dir_1, G9_AS_U16(base_yaw + G9_ANGLE_QUARTER_TURN));
        G9Vec3_SubDelta(&delta_1, &fwd_vec, &dir_1);
        G9Vec3_AddInPlace(&mgr->slots[1].pos, &delta_1);

        dir_2 = g_G9FormationUnitZRead;
        G9Vec3_RotateY(&dir_2, G9_AS_U16(base_yaw + G9_ANGLE_THREE_QUARTER));
        G9Vec3_SubDelta(&delta_2, &fwd_vec, &dir_2);
        G9Vec3_AddInPlace(&mgr->slots[2].pos, &delta_2);

        dir_3 = g_G9FormationUnitZRead;
        G9Vec3_RotateY(&dir_3, G9_AS_U16(base_yaw + G9_ANGLE_HALF_TURN));
        G9Vec3_SubDelta(&delta_3, &fwd_vec, &dir_3);
        G9Vec3_AddInPlace(&mgr->slots[3].pos, &delta_3);
    }
}
