// FUN_0208092c - readable. matched: src/arm9/FUN_0208092c.c
/* Look up an actor effect slot by index and start its animation sequence if valid. */
#include <psz_gameplay_v2.h>

void ActorFxTable_StartBySlot(s32 slot_idx)
{
    ActorFxSlot *fx_slot = ActorFxTable_GetSlot(slot_idx);
    if (fx_slot)
        ActorFxSlot_Start(fx_slot);
}
