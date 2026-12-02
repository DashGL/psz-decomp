// FUN_020aaa4c - readable. matched: src/arm9/FUN_020aaa4c.c
/* Populate an actor action packet's status bitmasks from active status effects and dispatch by action kind. */
#include <psz_ui_v5.h>

void ActorAction_BuildStatusMask(ActorStatusSource *src, ActorActionPacket *pkt, s32 extra_arg)
{
    s32 bit_idx;

    for (bit_idx = 0; bit_idx < ACTOR_STATUS_BIT_COUNT; bit_idx++) {
        if (ActorStatus_HasFlag(src->status_sub, bit_idx))
            pkt->status_mask_a |= 1 << bit_idx;
    }
    if (src->stance_mode == ACTOR_STANCE_SPECIAL_VAL)
        pkt->status_mask_a |= ACTOR_STATUS_MASK_STANCE;
    if (ActorStatus_HasGroupB(src->status_sub))
        pkt->status_mask_b |= ACTOR_STATUS_MASK_B;
    if (ActorStatus_HasGroupC(src->status_sub))
        pkt->status_mask_c |= ACTOR_STATUS_MASK_C;
    switch (pkt->action_kind) {
    case 0:
    case 1:
        ActorAction_DispatchMelee(src, pkt, extra_arg);
        break;
    case 2:
        ActorAction_DispatchTech(src, pkt, extra_arg);
        break;
    }
}
