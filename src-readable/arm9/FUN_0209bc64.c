// FUN_0209bc64 - readable. matched: src/arm9/FUN_0209bc64.c
//
// Handles incoming network packets for stage mine/hazard traps: sets arming
// flags (type 0), spawns detonation visuals and SFX in the matching area
// (type 1), or marks the trap actor for local stagger follow-up (type 2).

#include "psz_arm9_final_c.h"

#pragma always_inline on

static inline enum FcBoolEnum fc_has_flag1(u8 val)
{
    enum FcBoolEnum flag = FC_BOOL_TRUE;
    if (!(val & 1))
        flag = FC_BOOL_FALSE;
    return flag;
}

#ifdef __cplusplus
extern "C" {
#endif

void MineTrap_HandleNetPacket(FcTrapNetPacket *pkt)
{
    FcTrapEffectDesc effect;
    FcArrVec3 position, large_scale, small_scale;
    FcItemKey key;
    u8 *flags;
    FcTrapActorFlags *actor;
    int pkt_type, idx;

    FC_StageObjDecodeKey(&key, pkt->obj_key);
    flags = FC_StageObjGetFlagPtr(FC_StageFlagsMgr, &key);
    pkt_type = pkt->pkt_type;
    if (pkt_type == 0)
        *flags |= 1;
    else if (pkt_type == 1) {
        if (!fc_has_flag1(*flags))
            *flags |= 1;
        *flags |= 2;
        if (!FC_StageAreaMatchKey(FC_STAGE_AREA_STATE->area_key, &key))
            return;
        position.v[0] = pkt->pos_x;
        position.v[1] = pkt->pos_y;
        position.v[2] = pkt->pos_z;
        effect.h0 = 65535;
        effect.h1 = 65535;
        for (idx = 0; idx < 5; idx++)
            effect.h2[idx] = 65535;
        effect.w4 = -1;
        effect.w5 = -1;
        effect.w6 = 4096;
        effect.flags = 0;
        FC_ArrVec3Set(&effect.pos, 0, 0, 0);
        FC_ArrVec3Set(&effect.scale, 4096, 4096, 4096);
        effect.rot0 = 0;
        effect.rot1 = 0;
        effect.rot2 = 0;
        effect.rot3 = 0;
        effect.w16 = -1;
        effect.w17 = -1;
        effect.w18 = -1;
        effect.w19 = -1;
        effect.w20 = 0;
        effect.flags |= 2;
        effect.effect_id = 149;
        effect.owner_slot = -1;
        effect.w23 = 0;
        effect.w24 = 0;
        if (pkt->trap_kind == 0) {
            effect.effect_id = 11;
            FC_StagePlaySfxArr(72, 0, &position);
            large_scale.v[0] = 16384;
            large_scale.v[1] = 16384;
            large_scale.v[2] = 16384;
            effect.scale = large_scale;
        } else {
            effect.effect_id = 40;
            small_scale.v[0] = 8192;
            small_scale.v[1] = 8192;
            small_scale.v[2] = 8192;
            effect.scale = small_scale;
            FC_StagePlaySfxArr(4, 8, &position);
        }
        effect.pos = position;
        FC_EffectSpawnDesc(&effect, 0, 0);
    } else if (pkt_type == 2) {
        void *ent = FC_EntityTableLookup(FC_EntityTableMgr, pkt->target_id);
        if (ent) {
            actor = FC_EntityAsTrapActor(ent);
            if (actor && FC_PlayerGetSlotMode(pkt->slot_idx) == 1)
                actor->trap_flags |= 16;
        }
    }
}

#ifdef __cplusplus
}
#endif
