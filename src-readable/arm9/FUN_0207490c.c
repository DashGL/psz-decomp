// FUN_0207490c - readable. matched: src/arm9/FUN_0207490c.c
/* Return the friend invite state for a valid non-local party slot, or 0 otherwise. */
#include <psz_action_ui.h>

int WifiSession_GetFriendInviteState(WifiSession *session, int slot_idx)
{
    if (slot_idx >= 0 && slot_idx < NET_PARTY_MAX_SLOTS && slot_idx != WifiSession_GetLocalSlot(session))
        return session->friend_slots[slot_idx].invite_state;
    return 0;
}
