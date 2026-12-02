// FUN_020b9378 - readable. matched: src/arm9/FUN_020b9378.c
/* Pack active character status flags into an action packet and dispatch by action kind. */
#include <psz_engine_v4.h>

void CharStatus_PackActionFlags(CharStatusHolder *holder, ActionFlagPacket *pkt, s32 extra)
{
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < CHAR_STATUS_SLOT_COUNT; slot_idx++)
        if (CharStatus_HasFlag(holder->status_block, slot_idx))
            pkt->status_mask |= 1 << slot_idx;
    if (holder->combat_mode == CHAR_COMBAT_MODE_EXTRA)
        pkt->status_mask |= 16;
    if (CharStatus_HasResist(holder->status_block))
        pkt->resist_mask |= 3;
    if (CharStatus_HasSpecial(holder->status_block))
        pkt->special_mask |= 1;
    switch (pkt->kind) {
    case 0:
    case 1:
        CharStatus_ApplyAttackFlags(holder, pkt, extra);
        break;
    case 2:
        CharStatus_ApplyTechFlags(holder, pkt, extra);
        break;
    }
}
