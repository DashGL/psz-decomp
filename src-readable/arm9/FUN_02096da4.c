// FUN_02096da4 - readable. matched: src/arm9/FUN_02096da4.c
//
// Evaluates the partner NPC AI decision tree each tick: executes queued
// commands, selects skills/techniques with optional cast delay, or chooses
// basic attack combos before running post-tick cleanup.

#include "psz_arm9_final_c.h"

void NpcAiCtrl_DecideAction(FcNpcAiCtrl *ai)
{
    int selected, limit0, limit1, limit2, limit3, delay, pair;
    s16 desc0[6], desc1[6];
    FcAiPair2 copy, bytes;

    FC_PartyReadActorPos(*ai->actor_id_ptr, ai->actor_pos);
    FC_NpcAiPreTick(ai);
    if (ai->sub_ctrl) {
        FC_NpcAiSubTick(ai->sub_ctrl);
        if (!FC_NpcAiIsEnabled(ai))
            return;
        selected = 0;
        do {
            if (FC_NpcAiCheckBusy(ai))
                break;
            if (FC_NpcAiHasQueuedCmd(ai) && FC_NpcAiCanAct(ai)) {
                if (FC_ENUM_BOOL(ai->queued_kind == 0) != FC_BOOL_FALSE) {
                    FC_NpcAiApplyParam(ai, ai->queued_param);
                    FC_NpcAiGetActionLimit(&limit0, ai, &ai->queued_id);
                    if (FC_NpcAiCheckCooldown(ai, &limit0))
                        break;
                    FC_NpcAiCommitAction(ai, &ai->queued_id);
                    FC_NpcAiClearQueuedCmd(&ai->queued_kind);
                    break;
                }
                FC_NpcAiReadSkillDesc(ai, desc0, ai->queued_id);
                FC_NpcAiApplyParam(ai, ai->queued_param);
                FC_NpcAiGetActionLimit(&limit1, ai, desc0 + 2);
                if (FC_NpcAiCheckCooldown(ai, &limit1))
                    break;
                FC_NpcAiSpendSkillCost(ai, desc0 + 2);
                FC_NpcAiNotifyActionMgr(ai->action_mgr, ai->owner_idx, ai->queued_id);
                FC_NpcAiCommitAction(ai, desc0 + 2);
                FC_NpcAiClearQueuedCmd(&ai->queued_kind);
                break;
            }
            if (FC_NpcAiPickSkill(ai, &selected)) {
                FC_NpcAiReadSkillDesc(ai, desc1, selected);
                delay = FC_NpcAiCalcCastDelay(ai, desc1);
                if (delay <= 0) {
                    FC_NpcAiGetActionLimit(&limit2, ai, desc1 + 2);
                    if (FC_NpcAiCheckCooldown(ai, &limit2))
                        break;
                    FC_NpcAiSpendSkillCost(ai, desc1 + 2);
                    FC_NpcAiNotifyActionMgr(ai->action_mgr, ai->owner_idx, selected);
                    FC_NpcAiCommitAction(ai, desc1 + 2);
                } else {
                    FC_NpcAiQueueDelayedSkill(ai, FC_AS_S16(selected), ai->default_arg, delay);
                    FC_NpcAiNotifyActionMgr(ai->action_mgr, ai->owner_idx, selected);
                    FC_NpcAiCommitAction(ai, FC_AiEmptyPair);
                }
                break;
            }
            if (FC_ENUM_BOOL(FC_NOT_ZERO(ai->idle_state)) != FC_BOOL_FALSE || FC_NpcAiCheckRetreat(ai))
                break;
            if (FC_NpcAiCanBasicAttack(ai) && FC_NpcAiCanAct(ai)) {
                if (ai->queued_pair[0] == 0) {
                    pair = FC_NpcAiChooseComboPair(ai);
                    bytes.b[0] = pair;
                    bytes.b[1] = FC_AS_UINT(pair) >> 8;
                    copy = bytes;
                    FC_NpcAiSetComboPair(ai->queued_pair, &copy);
                }
                FC_NpcAiGetActionLimit(&limit3, ai, ai->queued_pair);
                if (FC_NpcAiCheckCooldown(ai, &limit3))
                    break;
                FC_NpcAiCommitAction(ai, ai->queued_pair);
                FC_NpcAiSetComboPair(ai->queued_pair, FC_AiEmptyPair);
            } else {
                ai->idle_state = 5;
                ai->idle_timer = 0;
            }
        } while (0);
        FC_NpcAiPostTick(ai);
    }
}
