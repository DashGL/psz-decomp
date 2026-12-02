// FUN_020c09bc - readable. matched: src/arm9/FUN_020c09bc.c
/* Insert or remove a validated friend key in the recent-key table according to action mode. */
#include <psz_engine_v3.h>

s32 FriendRoster_ApplyKeyAction(s32 mode, u32 key_lo, u32 key_hi)
{
    if (DWC_CheckFriendKey(g_FriendDwcUserData, key_lo, key_hi) == 1) {
        switch (mode) {
        case 0:
        case 1:
            FriendKey_InsertFront(key_lo, key_hi, g_FriendRecentKeys, FRIEND_ROSTER_CAPACITY);
            return 1;
        case 2:
            FriendKey_Remove(key_lo, key_hi, g_FriendRecentKeys, FRIEND_ROSTER_CAPACITY);
            return 1;
        }
    }
    return 0;
}
