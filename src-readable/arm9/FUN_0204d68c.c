// FUN_0204d68c - readable. matched: src/arm9/FUN_0204d68c.c
/* Allocate, construct, and bind a weapon FX holder to its owner and request. */
#include <psz_stage_v3.h>

WeaponFxHolderV3 *WeaponFxHolder_Create(void *owner, void *req)
{
    WeaponFxHolderV3 *holder = psz_new(WEAPON_FX_HOLDER_SIZE);
    if (holder)
        holder = WeaponFxHolder_Ctor(holder);
    if (holder)
        WeaponFxHolder_SetOwnerAndReqV3(holder, owner, req);
    return holder;
}
