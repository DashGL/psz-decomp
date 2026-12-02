// FUN_0203d34c - readable. matched: src/arm9/FUN_0203d34c.c
/* Return 1 when the player actor has a valid anchor ID (not 0xffffffff). */
#include <psz_stage_ext.h>

s32 PlayerActor_HasAnchor(PlayerActorExt *actor)
{
    return actor->anchor_id != STAGE_EXT_SENTINEL_NONE;
}
