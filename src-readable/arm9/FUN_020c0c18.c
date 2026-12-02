// FUN_020c0c18 - readable. matched: src/arm9/FUN_020c0c18.c
/* Return the FriendManager singleton, allocating and constructing it on first use. */
#include <psz_engine_v3.h>

FriendManager *FriendMgr_GetOrCreate(void)
{
    if (!g_FriendState.instance) {
        FriendManager *created = psz_new(FRIEND_MGR_ALLOC_SIZE);
        if (created)
            created = FriendMgr_Ctor(created);
        g_FriendState.instance = created;
    }
    return g_FriendState.instance;
}
