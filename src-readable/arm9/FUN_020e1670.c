// FUN_020e1670 - readable. matched: src/arm9/FUN_020e1670.c
/* Look up a peer by profile ID, activate its connection slot, and return the slot. */
#include "psz_upper_v6.h"

s32 *DwcConn_GetSlotByProfileId(s32 profile_id, s32 peer_count)
{
    u8 slot_idx = 0;
    for (; slot_idx < peer_count; slot_idx++) {
        if (profile_id == g_DwcMainWorkAlt->profile_ids[slot_idx])
            break;
    }
    if (slot_idx >= peer_count)
        return 0;
    Upper6_DwcConn_SetIndexFromConn(DwcConn_GetByAid(g_DwcMainWorkAlt->aid_list[slot_idx]));
    return Upper6_DwcConn_GetActiveSlot();
}
