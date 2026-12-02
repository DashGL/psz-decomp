// FUN_020c0c78 - readable. matched: src/arm9/FUN_020c0c78.c
/* Populate a DWC friend-data entry from the local player's friend key. */
#include <psz_engine_v3.h>

s32 FriendMgr_BuildLocalFriendData(void *out_data)
{
    u64 local_key = DWC_CreateFriendKey(g_FriendDwcUserData);
    if (!local_key)
        return 0;
    DWC_FriendKeyToData(out_data, ENG3_U64_LO(local_key), ENG3_U64_HI(local_key));
    return 1;
}
