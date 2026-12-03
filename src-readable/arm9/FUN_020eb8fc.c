// FUN_020eb8fc - readable. matched: src/arm9/FUN_020eb8fc.c
/* Static initializer thunk clearing the global friend profile cache. */
#include "psz_upper_v1.h"

u32 StaticInit_FriendProfileCache(void)
{
    return FriendProfileCache_Clear(g_StaticFriendProfileCache);
}
