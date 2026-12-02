// FUN_0207472c - readable. matched: src/arm9/FUN_0207472c.c
/* Update a remote party member's friend mode and propagate it to the friend manager. */
#include <psz_action_ui.h>

int WifiSession_SetFriendMode(WifiSession *session, int slot_idx, u8 friend_mode)
{
    if (WifiSession_IsOnlineReady(session) == 1
        && slot_idx >= 0
        && slot_idx < NET_PARTY_MAX_SLOTS
        && slot_idx != WifiSession_GetLocalSlot(session)) {
        session->friend_modes[slot_idx] = friend_mode;
        FriendMgr_SetSlotMode(friend_mode, ActionUi_ReadUnalignedU64(session, slot_idx));
        return 1;
    }
    return 0;
}
