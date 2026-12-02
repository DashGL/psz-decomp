// FUN_0208ebb4 - readable. matched: src/arm9/FUN_0208ebb4.c
/* When acting as local host, filter switch mask flags by quest kill progress and broadcast packet. */
#include <psz_net.h>

extern s32 g_GameConfig;

void NetSync_SendSwitchPacket(NetSwitchSyncPkt *src_pkt)
{
    NetSwitchSyncPkt out_pkt;

    if (GameConfig_IsLocalHost(&g_GameConfig)) {
        u32 kill_total;

        NetSync_BuildSwitchPacket(&out_pkt, src_pkt->desc_key, 1, src_pkt->room_arg, src_pkt->mask_flags, src_pkt->linked_tag, src_pkt->diff_id);
        kill_total = QuestManager_GetKillTotal(QuestManager_GetInstance());
        if (kill_total < NET_SWITCH_KILL_LIMIT) {
            if (kill_total == 1) {
                if (out_pkt.mask_flags & NET_SWITCH_MASK_BIT1)
                    out_pkt.mask_flags &= ~NET_SWITCH_MASK_BIT0;
            } else
                out_pkt.mask_flags = 0;
        }
        NetSession_SendPacket(&out_pkt);
    }
}
