// FUN_020c0a08 - readable. matched: src/arm9/FUN_020c0a08.c
/* Promote a validated 64-bit friend key to the front of the recent-key table. */
#include <psz_engine_v3.h>

s32 FriendRoster_PromoteRecentKey(u64 key)
{
    if (DWC_CheckFriendKey(g_FriendDwcUserData, ENG3_U64_LO(key), ENG3_U64_HI(key)) == 1) {
        if (FriendKey_MoveToFront(key, g_FriendRecentKeys, FRIEND_ROSTER_CAPACITY) == 1)
            return 1;
        return 0;
    }
    return 1;
}
