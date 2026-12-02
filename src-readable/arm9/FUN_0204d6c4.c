// FUN_0204d6c4 - readable. matched: src/arm9/FUN_0204d6c4.c
/* Construct a weapon FX holder with cleared slots and default FX request prefix. */
#include <psz_stage_v3.h>

WeaponFxHolderV3 *WeaponFxHolder_Ctor(WeaponFxHolderV3 *holder)
{
    s32 slot_idx;
    STAGE_V3_ASSIGN_VTABLE(holder->vtable, g_WeaponFxHolderVtableV3);
    holder->owner = 0;
    STAGE_V3_ZERO_BYTES(holder->slot_handles, 8);
    FxReq_CopyPrefixStructV3(&holder->req_head, g_WeaponFxReqDefaultV3);
    CombatFxReq_InitV3(&holder->req_head);
    for (slot_idx = 0; slot_idx < 2; slot_idx++)
        holder->slot_handles[slot_idx] = 0;
    return holder;
}
