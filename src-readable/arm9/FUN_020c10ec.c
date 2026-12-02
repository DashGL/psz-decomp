// FUN_020c10ec - readable. matched: src/arm9/FUN_020c10ec.c
/* Count the number of valid active friend entries in the 64-slot roster table. */
#include <psz_engine_v3.h>

s32 FriendRoster_CountActive(void)
{
    return DWC_CountValidFriends(FRIEND_KEY_TABLE_ADDR, FRIEND_ROSTER_CAPACITY);
}
