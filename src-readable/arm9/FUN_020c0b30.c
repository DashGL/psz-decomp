// FUN_020c0b30 - readable. matched: src/arm9/FUN_020c0b30.c
/* Recreate and clear DWC user data when the manager dirty flag is set. */
#include <psz_engine_v3.h>

s32 FriendMgr_FlushDirtyUserData(FriendManager *mgr)
{
    if (mgr->dirty_flag == 1) {
        DWC_CreateUserData(ENG3_ADDR_NOFOLD_VOID(g_FriendDwcUserData), GameCode_GetLocalId());
        DWC_ClearDirtyFlag(ENG3_ADDR_NOFOLD_VOID(g_FriendDwcUserData));
        FriendDwc_MarkSynced();
        mgr->dirty_flag = 0;
        return 1;
    }
    return 0;
}
