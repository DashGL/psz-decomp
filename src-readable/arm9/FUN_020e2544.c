// FUN_020e2544 - readable. matched: src/arm9/FUN_020e2544.c
/* Fetch a friend's GP status string and Base64-decode its binary payload. */
#include "psz_upper_v6.h"

s32 DwcFriend_GetStatusDataEx(s32 friend_data, s32 out_num_host, s32 out_max_host, char *out_buf, s32 *out_size)
{
    char status_str[DWC_FRIEND_STATUS_BUF_SIZE];
    s32 friend_status = Upper6_DwcFriend_GetStatusImpl(friend_data, out_num_host, out_max_host, status_str);
    if (friend_status == 0) {
        *out_size = -1;
        return friend_status;
    }
    *out_size = DwcBase64_Decode(status_str, Upper6_StrLen(status_str), 0, 0);
    if (out_buf == 0 || *out_size == -1)
        return friend_status;
    DwcBase64_Decode(status_str, Upper6_StrLen(status_str), out_buf, *out_size);
    return friend_status;
}
