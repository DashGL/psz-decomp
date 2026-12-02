// FUN_020a0100 - readable. matched: src/arm9/FUN_020a0100.c
/* Trigger an unused stage warp pad, resetting local and remote player actions and broadcasting the warp packet. */
#include <psz_ui_v5.h>

void StageWarpPadObj_TriggerWarp(StageWarpPadObj *pad)
{
    if (!(pad->state_flags & STAGE_WARP_PAD_FLAG_USED) && !UI_ENUM_BIT(*pad->flag_byte_ptr, STAGE_TRIGGER_BIT_OPEN)) {
        s32 slot_idx;
        StageWarpPktBuf pkt;
        void *net_actor;

        pad->state_flags |= STAGE_WARP_PAD_FLAG_USED;
        if (g_LocalPlayerActor)
            LocalPlayer_ClearActionState(g_LocalPlayerActor);
        for (slot_idx = 0; slot_idx < STAGE_WARP_PAD_PLAYER_COUNT; slot_idx++) {
            net_actor = NetPlayer_FindBySlot(slot_idx);
            if (net_actor)
                NetPlayer_SetActionState(net_actor, 0);
        }
        StageObj_ReadNetTag(pkt.sbytes, pad);
        pkt.sbytes[4] = 1;
        pkt.sbytes[5] = 0;
        pkt.sbytes[6] = 0;
        pkt.sbytes[7] = 0;
        pkt.sbytes[8] = pkt.sbytes[0];
        pkt.sbytes[9] = pkt.sbytes[1];
        pkt.sbytes[10] = pkt.sbytes[2];
        pkt.sbytes[11] = pkt.ubytes[3];
        pkt.sbytes[12] = 0;
        pkt.sbytes[13] = 0;
        pkt.sbytes[14] = 0;
        pkt.sbytes[15] = 0;
        pkt.sbytes[6] = STAGE_WARP_PKT_CMD_A;
        pkt.sbytes[7] = STAGE_WARP_PKT_CMD_B;
        pkt.sbytes[4] = STAGE_WARP_PKT_TYPE;
        NetSync_SendStageEvent(&pkt.sbytes[4]);
    }
}
