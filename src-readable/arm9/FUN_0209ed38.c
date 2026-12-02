// FUN_0209ed38 - readable. matched: src/arm9/FUN_0209ed38.c
/* Validate that a WorldFx slot key has group_idx in 0..4 and slot_idx in 1..24. */
#include <psz_net_ext.h>

#ifdef __cplusplus
extern "C" {
s32 WorldFxSlotKey_IsValid(WorldFxSlotKeyCpp *slot_key)
{
    s32 valid_upper = 0;
    s32 valid_lower = 0;
    s32 valid_group = 0;

    if (slot_key->group_idx >= 0 && slot_key->group_idx < NPC_SLOT_COUNT)
        valid_group = 1;
    if (valid_group)
        if (slot_key->slot_idx > 0)
            valid_lower = 1;
    if (valid_lower)
        if (slot_key->slot_idx <= WORLD_FX_SLOT_MAX_B)
            valid_upper = 1;
    return valid_upper;
}
}
#endif
