// FUN_020be21c - readable. matched: src/arm9/FUN_020be21c.c
/* Map a DWC friend status code to PSZ's friend state, handling cross-region mismatches and payload. */
#include <psz_engine_v5.h>

void DwcFriend_ApplyStatusChange(DwcFriendEntry *entry, s32 dwc_status,
                                 const DwcFriendPayload *payload, const void *self_status)
{
    s32 mapped_state = 0;
    s32 can_join;

    switch (dwc_status) {
    case 0:
        mapped_state = 1;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        mapped_state = 2;
        break;
    case 1:
        mapped_state = 3;
        break;
    case 6:
        if (!payload->state_flag)
            mapped_state = 4;
        else
            mapped_state = 2;
        break;
    }
    if ((!DwcFriend_GetRegionFlag(self_status) && DwcFriend_GetRegionFlag(payload)) ||
        (DwcFriend_GetRegionFlag(self_status) && !DwcFriend_GetRegionFlag(payload))) {
        if (mapped_state)
            mapped_state = 1;
    }
    can_join = 0;
    if (mapped_state == 4) {
        if (entry->status_code == 2 || entry->status_code == 4)
            can_join = 1;
    }
    DwcFriend_SetStatusCode(entry, mapped_state);
    entry->joinable = ENG5_EQ_BOOL(can_join, 1);
    switch (entry->status_code) {
    case 0:
    case 1:
        MI_CpuFill8(&entry->payload, 0, DWC_FRIEND_PAYLOAD_BYTES);
        break;
    default:
        DwcFriend_CopyPayload(&entry->payload, payload);
        break;
    }
}
