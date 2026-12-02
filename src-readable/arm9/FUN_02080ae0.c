// FUN_02080ae0 - readable. matched: src/arm9/FUN_02080ae0.c
/* Look up an actor effect slot by actor index and stop its active sequence if valid. */
#include <psz_gameplay_v2.h>

void ActorFxTable_StopBySlot(s32 actor_idx, s32 send_notify)
{
    ActorFxSlot *fx_slot = ActorFxTable_GetSlot(actor_idx);
    if (fx_slot)
        Gp2_ActorFxSlotStop(fx_slot, send_notify);
}
