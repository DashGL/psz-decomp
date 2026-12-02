// FUN_0204c274 - readable. matched: src/arm9/FUN_0204c274.c
/* Allocate, construct, and initialize a stage weapon effect actor. */
#include <psz_stage_v3.h>

WeaponActorV3 *WeaponActor_Create(void *req, void *owner, void *item)
{
    WeaponActorV3 *actor = psz_new(WEAPON_ACTOR_SIZE);
    if (actor)
        actor = WeaponActor_Ctor(actor);
    if (actor)
        WeaponActor_InitV3(actor, req, owner, item);
    return actor;
}
