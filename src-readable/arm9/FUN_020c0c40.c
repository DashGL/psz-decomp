// FUN_020c0c40 - readable. matched: src/arm9/FUN_020c0c40.c
/* Destroy the active FriendManager singleton through its virtual destructor slot. */
#include <psz_engine_v3.h>

void FriendMgr_DestroyInstance(void)
{
    FriendManager *mgr = g_FriendState.instance;
    ENG3_SAFE_VTABLE_DESTROY_2X(mgr);
}
