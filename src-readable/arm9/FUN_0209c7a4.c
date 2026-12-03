// FUN_0209c7a4 - readable. matched: src/arm9/FUN_0209c7a4.c
/* Evaluate a party condition rule against self, leader, or allies and return the matching actor ID or -1. */
#include <psz_ui_v7.h>

s32 PartyStatusBoard_FindTarget(s8 *board_bytes, s32 cur_actor, PartyCondRule *rule)
{
    s32 rule_type = rule->rule_kind;
    s32 found_slot;
    s32 ally_idx;

    if (rule_type == 0) {
        s32 matched_slot = NPC_ACTION_NONE;
        s32 field_idx = rule->cond_field;

        if (UIV7_ENUM_BOOL(board_bytes[field_idx])) {
            matched_slot = cur_actor;
            if (field_idx == PARTY_STATUS_LEADER_IDX) {
                if (PartyStatusBoard_CheckMember(board_bytes, cur_actor, PARTY_STATUS_SUB_LEADER))
                    matched_slot = 0;
                else
                    matched_slot = NPC_ACTION_NONE;
            }
        }
        return matched_slot;
    }
    if (rule_type == 1) {
        if (PartyStatusBoard_CheckMember(board_bytes, cur_actor, rule->cond_field))
            return cur_actor;
        return NPC_ACTION_NONE;
    }
    found_slot = NPC_ACTION_NONE;
    if (PartyStatusBoard_CheckMember(board_bytes, Party_GetLeaderActorId(), rule->cond_field))
        found_slot = Party_GetLeaderActorId();
    else {
        for (ally_idx = 0; ally_idx < PARTY_STATUS_ALLY_SLOTS; ally_idx++) {
            if (NpcFormation_IsSlotActive(NpcFormation_GetMgr(), ally_idx)) {
                s32 ally_actor = NpcFormation_GetSlotActorId(NpcFormation_GetMgr(), ally_idx);
                if (ally_actor != cur_actor && PartyStatusBoard_CheckMember(board_bytes, ally_actor, rule->cond_field)) {
                    found_slot = ally_actor;
                    break;
                }
            }
        }
    }
    return found_slot;
}
