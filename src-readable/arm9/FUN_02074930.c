// FUN_02074930 - readable. matched: src/arm9/FUN_02074930.c
/* Advance an idle remote party slot's friend invite state and transmit an invite packet. */
#include <psz_action_ui.h>

int WifiSession_SendFriendInvite(WifiSession *session, int target_slot)
{
    int local_slot;
    FriendInvitePacket invite_pkt;
    PartyFriendSlot *friend_slot;

    if (target_slot >= 0 && target_slot < NET_PARTY_MAX_SLOTS) {
        local_slot = WifiSession_GetLocalSlot(session);
        if (target_slot != local_slot) {
            friend_slot = &session->friend_slots[target_slot];
            if (friend_slot->invite_state == FRIEND_INVITE_IDLE) {
                friend_slot->invite_state = friend_slot->pending_flag ? FRIEND_INVITE_PENDING : FRIEND_INVITE_SENT;
                FriendInvitePacket_Init(&invite_pkt);
                invite_pkt.sender_slot = local_slot;
                invite_pkt.target_slot = target_slot;
                NetSession_SendPacket(&invite_pkt);
                return 1;
            }
        }
    }
    return 0;
}
