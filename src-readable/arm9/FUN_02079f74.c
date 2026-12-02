// FUN_02079f74 - readable. matched: src/arm9/FUN_02079f74.c
/* Process a four-mode network field switch/item sync packet and update local switch flags or reply. */
#include <psz_game_v6.h>

void FieldSwitchNet_HandlePacket(G6SwitchSyncPacket *pkt)
{
    u8 *flag_byte = FieldSwitch_GetFlagPtr(g_FieldSwitchFlagsMgr, pkt->obj_key);
    s32 sync_mode = pkt->sync_mode;
    s32 sender_id = pkt->sender_id;
    G6SwitchReplyPacket reply_pkt;

    if (sync_mode == 0) {
        if (sender_id >= 0 && sender_id < G6_PARTY_MEMBER_COUNT)
            *flag_byte |= G6_AS_U8(1 << sender_id);
    } else if (sync_mode == 1) {
        if (sender_id >= 0 && sender_id < G6_PARTY_MEMBER_COUNT) {
            *flag_byte &= ~G6_AS_U8(1 << sender_id);
            if (sender_id != LocalNetState_GetPlayerId(g_LocalPlayerNetState)) {
                SwitchPacket_InitHeader(&reply_pkt, pkt->obj_key, 3);
                reply_pkt.item_code = pkt->item_code;
                reply_pkt.sender_id = G6_AS_U8(sender_id);
                NetMgr_SendPacket(&reply_pkt);
            }
        }
    } else if (sync_mode == 2) {
        *flag_byte |= 128u;
        StageData_MarkSwitchCollected(g_FieldDataMgr, pkt->obj_key);
    } else if (sync_mode == 3) {
        if (pkt->target_id == LocalNetState_GetPlayerId(g_LocalPlayerNetState))
            StageData_RecordSwitchItem(&g_FieldDataMgr->switch_state_base, pkt->item_code, sender_id);
    }
}
