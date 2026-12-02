// FUN_020c0c68 - readable. matched: src/arm9/FUN_020c0c68.c
/* Return the local player's 64-bit DWC friend key. */
#include <psz_engine_v3.h>

u64 FriendMgr_GetLocalFriendKey(void)
{
    return DWC_CreateFriendKey(g_FriendDwcUserData);
}
