// FUN_02074568 - readable. matched: src/arm9/FUN_02074568.c
/* Zero all four 60-byte party friend slots inside a Wi-Fi session. */
#include <psz_action_ui.h>

void WifiSession_ClearFriendSlots(WifiSession *session)
{
    int slot_idx;

    for (slot_idx = 0; slot_idx < NET_PARTY_MAX_SLOTS; slot_idx++)
        MI_CpuFill8(&session->friend_slots[slot_idx], 0, FRIEND_SLOT_BYTES);
}
