// FUN_020e2534 - readable. matched: src/arm9/FUN_020e2534.c
/* Query a friend's binary status data and byte size using default optional arguments. */
#include "psz_upper_v4.h"

u32 DwcFriend_GetStatusData(u32 friend_data, void *out_buf, u32 *out_size)
{
    return Upper4_DwcFriend_GetDataImpl(friend_data, 0, 0, out_buf, out_size);
}
