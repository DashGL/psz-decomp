// FUN_02080988 - readable. matched: src/arm9/FUN_02080988.c
/* Update all four global actor effect slots when the global slot array is allocated. */
#include <psz_gameplay_v2.h>

void ActorFxTable_UpdateAll(void)
{
    ActorFxSlot *slot_base = g_ActorFxArray;
    if (slot_base) {
        s32 slot_idx;
        for (slot_idx = 0; slot_idx < ACTOR_FX_SLOT_COUNT; slot_idx++)
            Gp2_ActorFxSlotUpdate(&slot_base[slot_idx]);
    }
}
