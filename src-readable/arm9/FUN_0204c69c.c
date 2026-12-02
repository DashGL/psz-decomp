// FUN_0204c69c - readable. matched: src/arm9/FUN_0204c69c.c
/* Forward an equipment refresh request to the weapon actor's FX holder if present. */
#include <psz_stage_v3.h>

void WeaponActor_RefreshFxHolder(WeaponActorV3 *actor, void *equip_arg)
{
    void *holder = actor->fx_holder;
    if (holder)
        WeaponFxHolder_RefreshEquipV3(holder, equip_arg);
}
