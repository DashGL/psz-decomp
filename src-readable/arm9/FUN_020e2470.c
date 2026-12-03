// FUN_020e2470 - readable. matched: src/arm9/FUN_020e2470.c
/* Query a friend's status string using default optional output arguments. */
#include "psz_upper_v4.h"

u32 DwcFriend_GetStatusString(u32 friend_data, void *out_str)
{
    return Upper4_DwcFriend_GetStatusImpl(friend_data, 0, 0, out_str);
}
