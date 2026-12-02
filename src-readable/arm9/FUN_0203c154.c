// FUN_0203c154 - readable. matched: src/arm9/FUN_0203c154.c
/* Return the player actor's active technique-cast state word at +0x208. */
#include <psz_stage_ext.h>

u32 PlayerActor_GetCastActive(PlayerActorExt *actor)
{
    return actor->cast_active;
}
