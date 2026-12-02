// FUN_0208087c - readable. matched: src/arm9/FUN_0208087c.c
/* Look up an ActorFx slot by index and forward setup parameters when the slot exists. */
#include <psz_gameplay_v3.h>

void ActorFxTable_SetupBySlot(s32 slot_idx, u32 fx_id, u32 option)
{
    void *slot = Gp3_ActorFxTableGetSlot(slot_idx);
    if (slot)
        Gp3_ActorFxSlotSetup(slot, slot_idx, fx_id, option);
}
