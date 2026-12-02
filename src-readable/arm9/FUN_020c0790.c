// FUN_020c0790 - readable. matched: src/arm9/FUN_020c0790.c
/* Copy the local player's self-profile record into the caller's output buffer. */
#include <psz_engine_v3.h>

s32 FriendMgr_CopySelfProfile(void *out_profile)
{
    SelfProfile_CopyOut(g_FriendSelfProfile, out_profile);
    return 1;
}
