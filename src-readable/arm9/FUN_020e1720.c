// FUN_020e1720 - readable. matched: src/arm9/FUN_020e1720.c
/* Remove a peer AID from the active matchmaking AID list if present. */
#include "psz_upper_v6.h"

s32 DwcConn_RemoveAidFromMatch(s32 target_aid)
{
    u8 *aid_list;
    s32 peer_count = Upper6_DwcMatch_GetAidListPtr(&aid_list);
    s32 slot_idx;
    for (slot_idx = 0; slot_idx < peer_count; slot_idx++) {
        if (aid_list[slot_idx] == target_aid)
            break;
    }
    if (slot_idx == peer_count)
        return 0;
    return Upper6_DwcMatch_RemoveSlot(slot_idx, peer_count);
}
