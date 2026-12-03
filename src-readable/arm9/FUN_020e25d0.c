// FUN_020e25d0 - readable. matched: src/arm9/FUN_020e25d0.c
/* Base64-encode binary status data and publish it to the GP location string. */
#include "psz_upper_v6.h"

s32 DwcFriend_SetOwnStatusData(const char *data_buf, u32 data_len)
{
    char encoded_buf[DWC_FRIEND_STATUS_BUF_SIZE];
    s32 encoded_len;
    if (g_DwcFriendGlobals.ctrl == 0 || Upper6_DwcLogin_IsLoggedIn() == 0)
        return 0;
    encoded_len = DwcBase64_Encode(data_buf, data_len, encoded_buf, DWC_FRIEND_STATUS_MAX_LEN);
    if (encoded_len == -1)
        return 0;
    encoded_buf[encoded_len] = 0;
    if (DwcFriend_SetGpStatus(-1, 0, encoded_buf) == 0)
        return 1;
    return 0;
}
