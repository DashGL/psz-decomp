// FUN_0203bf48 - readable. matched: src/arm9/FUN_0203bf48.c
/* Return 1 if the player actor is alive and resolves to an active party member slot. */
#include <psz_stage_ext.h>

s32 PlayerActor_IsActiveMember(PlayerActorExt *actor)
{
    s32 is_active = 0;
    if (!StageExt_PlayerIsDead(actor) && StageExt_PartyGetSlotById(actor->player_id))
        is_active = 1;
    return is_active;
}
