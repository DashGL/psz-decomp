// FUN_020e2480 - readable. matched: src/arm9/FUN_020e2480.c
/* Query a friend's online status, optionally extracting room occupancy counts and status string. */
#include "psz_upper_v9.h"

u8 DwcFriend_GetStatus(s32 profile_id, u8 *num_entry_out, u8 *max_entry_out, char *status_str_out)
{
    DwcGpBuddyStatus buddy_status;
    char num_buf[4];

    if (DwcFriend_GetBuddyStatusInfo(profile_id, &buddy_status)) {
        if (buddy_status.status_type == DWC_STATUS_TYPE_MATCH_SC) {
            if (num_entry_out) {
                if (Dwc_GetValueFromString(g_DwcStatusKeyNumEntry, num_buf, buddy_status.status_str, DWC_STATUS_DELIM_SLASH) > 0)
                    *num_entry_out = UPPER9_TO_U8(Upper9_StrToul(num_buf, 0, 10));
                else
                    *num_entry_out = 0;
            }
            if (max_entry_out) {
                if (Dwc_GetValueFromString(g_DwcStatusKeyMaxEntry, num_buf, buddy_status.status_str, DWC_STATUS_DELIM_SLASH) > 0)
                    *max_entry_out = UPPER9_TO_U8(Upper9_StrToul(num_buf, 0, 10));
                else
                    *max_entry_out = 0;
            }
        } else {
            if (num_entry_out)
                *num_entry_out = 0;
            if (max_entry_out)
                *max_entry_out = 0;
        }
        if (status_str_out)
            Upper9_StrCpy(status_str_out, buddy_status.location_str);
        return UPPER9_TO_U8(buddy_status.status_type);
    } else {
        if (num_entry_out)
            *num_entry_out = 0;
        if (max_entry_out)
            *max_entry_out = 0;
        return 0;
    }
}
