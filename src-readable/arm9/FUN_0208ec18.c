// FUN_0208ec18 - readable. matched: src/arm9/FUN_0208ec18.c
/* Handle an incoming warp/switch sync packet, updating stage flags and playing failure SE if rejected. */
#include <psz_ui_v7.h>

void WarpPortal_OnSyncPacket(WarpSyncPacket *pkt)
{
    u8 linked_key[4];
    u8 *flag_entry;
    s8 *base_key = pkt->key_bytes;
    s32 group_val;
    s32 sub_val;

    if (pkt->update_mask & 2) {
        group_val = pkt->linked_sub_id;
        FieldKey_Copy(linked_key, base_key);
        linked_key[3] = group_val;
        flag_entry = StageFlagStore_GetEntry(g_StageFlagStoreUnk, linked_key);
        *flag_entry |= 1;
        group_val = UIV7_VOLATILE_S8(pkt->group_id);
        sub_val = UIV7_VOLATILE_S8(base_key[2]);
        StageSync_NotifySwitch(StageSync_GetInstance()->flag_registry, sub_val, group_val, 1);
    }
    if (pkt->update_mask & 1) {
        flag_entry = StageFlagStore_GetEntry(g_StageFlagStoreUnk, base_key);
        *flag_entry |= 1;
        group_val = UIV7_VOLATILE_S8(pkt->group_id);
        sub_val = UIV7_VOLATILE_S8(base_key[2]);
        StageSync_NotifySwitch(StageSync_GetInstance()->flag_registry, sub_val, group_val, 0);
        if (pkt->update_mask & 2)
            *flag_entry |= 2;
    }
    if (pkt->sender_id == PartyNet_GetLocalSlot(g_PartyNetSessionUnk) &&
        pkt->update_mask == 0 &&
        FieldKey_Equals(g_ActiveRoomState->room_key, base_key))
        Sound_PlaySe(0, 5, 0, 0, -1);
}
