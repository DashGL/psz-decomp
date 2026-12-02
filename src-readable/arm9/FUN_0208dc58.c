// FUN_0208dc58 - readable. matched: src/arm9/FUN_0208dc58.c
/* Broadcast a special-wait sync packet (command 16) and enter special-wait locally when distinct. */
#include <psz_net.h>

void NetSync_SendSpecialWait(void *unused_ctx, s32 source_id, s32 target_id, s32 charge_pct)
{
    NetSpecialWaitPkt pkt;
    s32 copy_pos[3];
    NetActor *member;

    NetSync_InitSpecialPacket(&pkt);
    pkt.source_id = source_id;
    pkt.target_id = target_id;
    pkt.active_flag = 1;
    if (charge_pct >= 0 && charge_pct <= NET_CHARGE_PERCENT_MAX)
        pkt.charge_pct = charge_pct;
    else
        pkt.charge_pct = 0;
    NetSession_SendPacket(&pkt);
    if (pkt.target_id != pkt.source_id) {
        member = PartyMgr_GetMemberActor(pkt.source_id);
        if (member) {
            u16 yaw = member->yaw;
            s32 *src_pos = member->pos;

            copy_pos[0] = member->pos[0];
            copy_pos[1] = src_pos[1];
            copy_pos[2] = src_pos[2];
            PlayerAction_EnterSpecialWait(member, copy_pos, yaw, pkt.active_flag);
        }
    }
}
