// FUN_0209b358 - readable. matched: src/arm9/FUN_0209b358.c
//
// Updates a stage floating mine/hazard trap across trigger detection, rising
// launch, hovering bob with detonation broadcast, active hit-volume ticks,
// and local player stagger follow-up.

#include "psz_arm9_final_c.h"

void MineTrap_Update(FcMineTrapObj *trap)
{
    FcTrapPacket packet1;
    VecFx32 pos1, event_pos, pos2;
    FcTrapPacket packet2;
    VecFx32 saved;
    FcTrapDesc24 desc_copy;
    u32 identity1, identity2;
    u8 state = trap->state;

    if (state == 1) {
        u8 *actor = FC_LocalPlayerActor;
        if (actor && FC_LocalPlayerCanTrigger())
            trap->trap_flags |= 1;
        if (trap->trig_info->trigger_state == 1) {
            int flg = 1;
            if (!(FC_VOL_LOAD_U8(*trap->net_flags) & 1))
                flg = 0;
            if (flg == 0 && !(trap->trap_flags & 2)) {
                FC_StageObjReadIdentity(&identity1, trap);
                FC_TrapBuildPacket(&packet1, &identity1, 0);
                FC_NetEventSend(&packet1);
                trap->trap_flags |= 2;
            }
        }
    } else if (state == 2) {
        switch (trap->sub_state) {
        case 1: {
            int base_y;
            pos1 = trap->pos;
            base_y = trap->base_y;
            if (pos1.y < base_y + 10240) {
                int ratio = FX_Div(pos1.y - 4096, 6144);
                int tbl_idx = FC_AS_INT(FC_AS_U16(ratio << 2)) >> 4;
                int delta = FC_MineTrapFxMul(FC_SinCosTableUnk[tbl_idx * 2 + 1]);
                pos1.y = delta + (pos1.y + 410);
                if (pos1.y > trap->base_y + 10240)
                    pos1.y = trap->base_y + 10240;
            } else {
                int flg;
                pos1.y = base_y + 10240;
                flg = 1;
                if (!(FC_VOL_LOAD_U8(*trap->net_flags) & 1))
                    flg = 0;
                if (flg) {
                    if (!FC_FieldInCutscene() && trap->trig_info->trigger_state == 0 && (trap->trap_flags & 1)) {
                        event_pos = trap->pos;
                        FC_StagePlaySfxAt(4, 7, &event_pos);
                    }
                    trap->sub_state = 2;
                }
            }
            FC_StageObjSetPos(trap, &pos1);
            FC_StageObjSyncCollision(trap, &pos1, trap->yaw);
            trap->hover_pos = pos1;
            trap->cur_y = pos1.y;
            break;
        }
        case 2: {
            int tbl_idx;
            trap->sub_timer++;
            pos2 = trap->hover_pos;
            tbl_idx = ((trap->sub_timer % 30) * 0x888) >> 4;
            {
                int delta = FC_MineTrapFxMul(FC_SinCosTableUnk[tbl_idx * 2]);
                FC_VOL_ADD_INT(pos2.y, delta);
            }
            FC_StageObjSetPos(trap, &pos2);
            trap->cur_y = pos2.y;
            if (trap->sub_timer > trap->detonate_delay) {
                int flg = FC_NOT_ZERO(FC_VOL_LOAD_U8(*trap->net_flags) & 2);
                if (flg == 0 && !(trap->trap_flags & 4)) {
                    FC_StageObjReadIdentity(&identity2, trap);
                    FC_TrapBuildPacket(&packet2, &identity2, 1);
                    saved = trap->pos;
                    packet2.x = saved.x;
                    packet2.y = saved.y;
                    packet2.z = saved.z;
                    packet2.b19 = trap->meta->trap_kind;
                    FC_NetEventSend(&packet2);
                    trap->trap_flags |= 4;
                }
            }
            break;
        }
        }
    } else if (state == 3) {
        if (!FC_FieldInCutscene()) {
            if (!(trap->trap_flags & 8)) {
                s8 kind;
                int delay, minimum;
                desc_copy = FC_AS_TRAP_DESC24(trap->meta);
                kind = FC_TRAP_DESC_KIND(desc_copy);
                delay = (kind == 0) ? 15 : 5;
                minimum = (kind == 0) ? 10 : 0;
                if (trap->sub_timer < delay)
                    trap->sub_timer++;
                else
                    trap->trap_flags |= 8;
                if (trap->sub_timer > minimum)
                    FC_HitVolumeUpdate(&trap->hit_vol);
            }
        } else
            trap->trap_flags |= 8;
    } else if (state == 4) {
        if (trap->trap_flags & 16) {
            u8 *actor = FC_LocalPlayerActor;
            if (actor && FC_ActorIsPlayerKind(actor) && FC_ActorIsDead(actor))
                FC_PlayerApplyStagger(actor, 34);
            trap->trap_flags &= ~16U;
        }
    }
    FC_StageObjPostUpdate(trap);
}
