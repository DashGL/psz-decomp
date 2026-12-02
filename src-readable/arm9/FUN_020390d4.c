// FUN_020390d4 - readable. matched: src/arm9/FUN_020390d4.c
/* Return 1 if the player actor's sub-hidden flag bit (0x00800000) is set. */
#include <psz_stage_ext.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 PlayerActor_IsSubHidden(PlayerActorExt *actor)
{
    s32 is_hidden = STAGE_EXT_BOOL(actor->flags & PLAYER_FLAG_SUB_HIDDEN);
    if (is_hidden)
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
