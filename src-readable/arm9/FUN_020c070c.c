// FUN_020c070c - readable. matched: src/arm9/FUN_020c070c.c
/* Clear the FriendManager singleton pointer and free the manager object. */
#include <psz_engine_v3.h>

FriendManager *FriendMgr_Delete(FriendManager *mgr)
{
    g_FriendState.instance = 0;
    psz_delete(mgr);
    return mgr;
}
