// FUN_02097134 - readable. matched: src/arm9/FUN_02097134.c
/* Check whether an NPC action target descriptor is empty or holds an out-of-range slot index. */
#include <psz_net_ext.h>

s32 NpcActionTarget_IsInvalid(NpcActionTarget *target)
{
    if (!target->mode)
        return !target->value.byte_val;
    return target->value.slot_val < 0 || target->value.slot_val >= NPC_ACTION_TARGET_MAX;
}
