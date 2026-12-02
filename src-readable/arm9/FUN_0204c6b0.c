// FUN_0204c6b0 - readable. matched: src/arm9/FUN_0204c6b0.c
/* Update the WeaponActor's attached WeaponFxHolder if present. */
#include <psz_combat.h>

void WeaponActor_UpdateFxHolder(WeaponActor *actor)
{
    WeaponFxHolder *holder = actor->fx_holder;

    if (holder)
        WeaponFxHolder_Update(holder);
}
