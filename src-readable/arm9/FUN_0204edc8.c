// FUN_0204edc8 - readable. matched: src/arm9/FUN_0204edc8.c
/* Return non-zero when a GeneralItemParam is enabled (bit 15 clear) and matches flag_mask. */
#include <psz_combat.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 GeneralItemParam_HasUseFlag(const GeneralItemParam *item_info, u32 flag_mask)
{
    u16 use_flags = item_info->use_flags;

    return !(use_flags & GENERAL_ITEM_FLAG_DISABLED) && (use_flags & flag_mask);
}

#ifdef __cplusplus
}
#endif
