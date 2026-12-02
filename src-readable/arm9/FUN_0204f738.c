// FUN_0204f738 - readable. matched: src/arm9/FUN_0204f738.c
/* Validate an incoming party slot event and relay it to the network if this node is the host. */
#include <psz_stage_v5.h>

void BattleNet_ForwardSlotEventV5(BattleNetRelayInV5 *in_pkt)
{
    BattleNetRelayMsgV5 out_msg;
    s32 key_valid = 0;
    s32 local_id = PartyMgr_SlotToActorIdV5(NetSession_GetLocalSlotV5());
    s32 is_eligible;

    FX_V5_EVAL_ELIGIBLE(in_pkt->target_id, local_id, in_pkt->src_slot, is_eligible);
    if (NetKey_IsValidV5(in_pkt->tail_key))
        key_valid = 1;
    if (is_eligible && key_valid) {
        s32 host_id = PartyMgr_SlotToActorIdV5(NetSession_GetHostSlotV5());
        if (host_id == local_id) {
            NetPkt_InitHeaderV5(&out_msg);
            out_msg.sub_hdr = 0;
            out_msg.target_id = STAGE_V5_HANDLE_NONE;
            out_msg.reserved = 0;
            out_msg.arg_u16 = 0;
            out_msg.arg_a = 0;
            out_msg.arg_b = 0;
            NetPkt_InitAreaIdV5(&out_msg.tail_key);
            NetPkt_SetTypeV5(&out_msg, FX_V5_NET_MSG_CAT, FX_V5_NET_MSG_KIND, FX_V5_NET_MSG_SIZE);
            NetKey_SetDefaultV5(&out_msg.tail_key);
            out_msg.target_id = in_pkt->target_id;
            out_msg.arg_u16 = in_pkt->arg_u16;
            out_msg.arg_a = in_pkt->arg_a;
            out_msg.arg_b = in_pkt->arg_b;
            NetKey_CopyV5(&out_msg.tail_key, in_pkt->tail_key);
            NetPkt_SendV5(&out_msg);
        }
    }
}
