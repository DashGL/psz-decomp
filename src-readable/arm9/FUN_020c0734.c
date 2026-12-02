// FUN_020c0734 - readable. matched: src/arm9/FUN_020c0734.c
/* Populate the player profile name from DS firmware owner info when currently empty. */
#include <psz_engine_v5.h>

s32 FriendProfile_InitDefaultName(void)
{
    DsOwnerInfo owner_info;

    if (ENG5_EQ_BOOL(g_FriendSaveState.player_name.base.chars[0], 0) == 1) {
        ProfileName10 *dst_name;
        ProfileName10 *src_name;

        OS_GetOwnerInfo(&owner_info);
        ProfileName_Sanitize(&owner_info.nickname);
        dst_name = &g_FriendSaveState.player_name;
        src_name = &owner_info.nickname;
        dst_name->base = src_name->base;
        dst_name->tail = src_name->tail;
        g_FriendSaveState.player_name.base.chars[FRIEND_PROFILE_NAME_LEN] = 0;
        return 1;
    }
    return 0;
}
