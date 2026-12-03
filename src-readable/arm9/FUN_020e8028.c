// FUN_020e8028 - readable. matched: src/arm9/FUN_020e8028.c
/* Handle matchmaking close-wait handshake commands (13, 14, 15) from peers. */
#include "psz_arm9_final_d.h"

int FdDwcMatch_HandleCloseCmd(u32 profile_id, int cmd_type, int payload)
{
    if (FdDwcMain_GetState() != 6)
        return 1;
    switch (cmd_type) {
    case 13:
        if (FdDwcMatch_GetCnt()->state != 8) {
            FdDwcMatch_SetState(8);
            FdDwcMatch_InitCloseWait(payload);
        }
        if (!FdDwcMatch_SendCloseCmd(profile_id, 14))
            return 0;
        break;
    case 14:
        if (FdDwcMatch_GetCnt()->state == 14) {
            u64 now = FdOs_GetTick();
            FdDwcMatchCnt *p = FdDwcMatch_GetCnt();
            u64 dt = FD_TICKS_TO_MS_SHIFT(now, p->close_send_tick) >> 1;
            int aid;
            if (dt > 300) {
                p = FdDwcMatch_GetCnt();
                dt = (FD_TICKS_TO_MS_SHIFT(now, p->close_send_tick) >> 1) - 300;
                if (dt > FdDwcMatch_GetCnt()->field1b2)
                    FdDwcMatch_GetCnt()->field1b2 = dt;
            }
            aid = FdDwcMatch_FindAidByPid(profile_id, 0);
            if (aid != 0xff)
                FdDwcMatch_GetCnt()->close_ack_bitmap |= (1 << aid);
            if (FdDwcMatch_GetPeerBitmap(1) == FdDwcMatch_GetCnt()->close_ack_bitmap) {
                int i;
                for (i = 1; i <= FdDwcMatch_GetCnt()->connected_count; i++) {
                    if (!FdDwcMatch_SendCloseCmd(FdDwcMatch_GetCnt()->peer_profile_ids[i], 15))
                        return 0;
                }
                FdDwcMatch_SetState(15);
            }
        } else {
            if (!FdDwcMatch_SendCloseCmd(profile_id, 15))
                return 0;
        }
        break;
    case 15:
        if (FdDwcMatch_GetCnt()->state == 8)
            FdDwcMatch_NotifyMatchDone(2);
        break;
    }
    return 1;
}
