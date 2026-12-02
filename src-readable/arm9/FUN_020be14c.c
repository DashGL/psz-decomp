// FUN_020be14c - readable. matched: src/arm9/FUN_020be14c.c
/* Pack a friend slot's status payload and status string, submit to DWC, and apply status update. */
#include <psz_engine_v5.h>

void DwcFriend_UpdateStatus(DwcSession *session, s32 friend_idx,
                            s32 dwc_status, const s8 *status_str)
{
    DwcFriendPayload packed_payload;
    DwcFriendEntry *entries = session->friend_entries;

    if (entries && friend_idx >= 0 && friend_idx < DWC_FRIEND_COUNT) {
        DwcFriendEntry *entry = &entries[friend_idx];
        const s8 *scan_ptr;
        u32 str_len;

        TextTag_CopyNarrow(&packed_payload, &entry->payload);
        packed_payload.state_flag = entry->payload.state_flag;
        packed_payload.sub_flag = entry->payload.sub_flag;
        packed_payload.meta_word = entry->payload.meta_word;
        scan_ptr = status_str;
        str_len = 0;
        while (str_len < DWC_STATUS_STR_MAX && *scan_ptr) {
            str_len++;
            scan_ptr++;
        }
        DwcLib_SetOwnStatusData(status_str, ENG5_ALIGN_UP_4(str_len),
                                &packed_payload, DWC_FRIEND_PAYLOAD_BYTES);
        DwcFriend_ApplyStatusChange(entry, dwc_status, &packed_payload, session->self_status);
    }
}
