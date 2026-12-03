// FUN_020b588c - readable. matched: src/arm9/FUN_020b588c.c
/* Build and enqueue a randomized combat action packet targeting an enemy slot for an actor. */
#include "psz_upper_v7.h"
#pragma opt_common_subs off

void CombatAction_DispatchEnemy(void *unused_ctx, s32 actor_id, s32 enemy_slot_idx, s32 speed_divisor)
{
    UpperCombatActionPkt pkt;
    s32 target_info[17];
    if (CombatActor_IsValid(actor_id)) {
        s32 target_id = -1;
        s32 sub_param = 0;
        UpperEnemyMgr *enemy_mgr = g_EnemyMgr;
        if (enemy_mgr) {
            UpperEnemySlotObj *enemy_obj = EnemyMgr_GetSlotObj(enemy_mgr, enemy_slot_idx);
            s8 elem_kind;
            s32 variant_id;
            if (enemy_obj && UPPER7_TO_S32(enemy_obj->active_count) > 0) {
                if (EnemyObj_QueryTargetInfo(enemy_obj, sub_param, target_info)) {
                    target_id = target_info[16];
                    sub_param = target_info[12];
                }
            }
            elem_kind = UPPER7_TO_S8(Upper_RandRange(3));
            variant_id = Upper_RandRange(EnemyMgr_GetVariantRange(enemy_mgr->sub_table, elem_kind) + 1) + 1;
            pkt.cmd = 1;
            pkt.sub_flag = 0;
            pkt.kind = 0;
            pkt.param_count = 0;
            pkt.actor_id = -1;
            pkt.target_id = -1;
            pkt.elem_kind = 0;
            pkt.variant_id = 0;
            pkt.duration = 0;
            pkt.sub_param = 0;
            pkt.kind = 3;
            pkt.param_count = 6;
            pkt.cmd = 4;
            pkt.target_id = target_id;
            pkt.actor_id = actor_id;
            pkt.elem_kind = elem_kind;
            pkt.variant_id = variant_id;
            pkt.duration = (36 * UPPER_FX_ONE) / speed_divisor;
            pkt.sub_param = sub_param;
            CombatAction_Enqueue(&pkt);
        }
    }
}
