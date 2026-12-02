// FUN_020c1234 - readable. matched: src/arm9/FUN_020c1234.c
/* Clear pending friend-save load statuses and start an async load from primary or backup slot. */
#include <psz_engine_v5.h>
#pragma opt_propagation off

s32 FriendSave_BeginAsyncLoad(void)
{
    g_FriendSaveSlotStatus[0] = -1;
    g_FriendSaveSlotStatus[1] = -1;
    if (SaveMgr_IsReady()) {
        u8 *login_key = g_FriendLoginKey;

        if (DwcFriendKey_IsDirty(login_key) == 1)
            DwcFriendKey_ClearDirty(login_key);
        if (!SaveMgr_StartAsyncLoad(0, &g_FriendSaveState, &g_FriendSaveSlotResult[0])) {
            if (SaveMgr_StartAsyncLoad(1, &g_FriendSaveState, &g_FriendSaveSlotResult[1]))
                return 1;
        } else {
            return 1;
        }
    }
    return 0;
}
