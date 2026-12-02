// FUN_02080898 - readable. matched: src/arm9/FUN_02080898.c
/* Return a pointer to one of the four global actor effect slots for index [0, 4), else null. */
#include <psz_gameplay_v2.h>

ActorFxSlot *ActorFxTable_GetSlot(s32 slot_idx)
{
    int in_range;
    ActorFxSlot *slot_base;
    if (slot_idx >= 0 && slot_idx < ACTOR_FX_SLOT_COUNT)
        in_range = 1;
    else
        in_range = 0;
    if (in_range) {
        slot_base = g_ActorFxTable;
        if (slot_base)
            return &slot_base[slot_idx];
    }
    return 0;
}
