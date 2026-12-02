// FUN_0204c684 - readable. matched: src/arm9/FUN_0204c684.c
/* Query the WeaponActor's attached WeaponFxHolder if present, otherwise return 0. */
#include <psz_combat.h>

s32 WeaponActor_QueryFxHolder(WeaponActor *actor, void *query_arg)
{
    s32 query_res = 0;

    if (actor->fx_holder)
        query_res = WeaponFxHolder_Query(actor->fx_holder, query_arg);
    return query_res;
}
