// FUN_0203c338 - readable. matched: src/arm9/FUN_0203c338.c
/* Map a selector to a technique category index and return the player's learned level for it. */
#include <psz_stage_v4.h>

s32 PlayerActor_GetMappedTechLevel(PlayerActorV4 *actor, s32 tech_selector)
{
    s32 tech_cat = PlayerActor_MapKindToIndexV4(actor, tech_selector);
    return CharStat_GetTechLevelV4(&actor->sub_vtable, tech_cat);
}
