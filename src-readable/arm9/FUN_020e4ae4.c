// FUN_020e4ae4 - readable. matched: src/arm9/FUN_020e4ae4.c
/* Process matchmaking SYN/SYN-ACK/ACK handshake packets between host and joining peers to synchronize AIDs and RTT. */
#include "psz_arm9_final_d.h"

void FdDwcMatch_HandleSynAck(int sender_aid, int pkt_type, u8 *payload)
{
    int val;
    FdDwcMatchCnt *cnt;

    switch (pkt_type) {
    case 2:
        if (FdDwcMatch_GetCnt()->state == 1) {
            if (payload[0] == 1)
                FdDwcMatch_GetCnt()->match_opt_flag = 0;
            val = payload[1];
            FdDwcMatch_GetCnt()->peer_aids[val] = payload[2];
            cnt = FdDwcMatch_GetCnt();
            cnt->peer_profile_ids[val] = FdDwcMatch_GetCnt()->my_profile_id;
            if (FdDwcMatch_GetCnt()->match_type == 0 || FdDwcMatch_GetCnt()->match_type == 1) {
                FdDwcMatchCnt *dst = FdDwcMatch_GetCnt();
                dst->peer_limit = FdDwcMatch_GetCnt()->connected_count;
            }
            FdDwcMatch_GetCnt()->syn_retry_cnt = 0;
            FdDwcMatch_SetState(9);
        }
        FdDwcMatch_SendSynAck(sender_aid, 3);
        break;
    case 3:
        if (FdDwcMatch_GetCnt()->state == 0x10) {
            FdDwcMatch_GetCnt()->syn_ack_bitmap |= 1 << sender_aid;
            val = payload[0] | (payload[1] << 8);
            if (val > FdDwcMatch_GetCnt()->rtt_half)
                FdDwcMatch_GetCnt()->rtt_half = val;
            val = FdDwcMatch_GetPeerBitmap(0);
            if (val == FdDwcMatch_GetCnt()->syn_ack_bitmap) {
                int idx;
                for (idx = 1; idx <= FdDwcMatch_GetCnt()->connected_count; idx++)
                    FdDwcMatch_SendSynAck(FdDwcMatch_GetCnt()->peer_aids[idx], 4);
                FdDwcMatch_SetState(0x11);
            }
            break;
        }
        FdDwcMatch_SendSynAck(sender_aid, 4);
        break;
    case 4:
        if (FdDwcMatch_GetCnt()->state == 9)
            FdDwcMatch_OnStepDone(4);
        break;
    }
}
