// FUN_0203d02c - readable. matched: src/arm9/FUN_0203d02c.c
/* Return 1 if the local player exists and is in alt class mode 2 or has the motion-busy flag. */
#include <psz_stage_ext.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 LocalPlayer_IsBusyOrAltClass(void)
{
    PlayerActorExt *local_actor = g_LocalPlayerActor;
    if (local_actor) {
        if (local_actor->class_mode == PLAYER_CLASS_FLAG_ALT ||
            STAGE_EXT_BOOL(local_actor->flags & PLAYER_FLAG_MOTION_BUSY))
            return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
