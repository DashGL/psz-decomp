// FUN_02080b24 - readable. matched: src/arm9/FUN_02080b24.c
/* Unregister the actor effect .rel slot if active, free its raw buffer, and clear the table. */
#include <psz_gameplay_v2.h>

void ActorFxSlot_Release(ActorFxSlot *fx_slot)
{
    if (fx_slot->registered) {
        Gp2_RelUnregisterSlot(fx_slot);
        fx_slot->registered = 0;
    }
    if (fx_slot->raw_buf) {
        psz_delete_array(fx_slot->raw_buf);
        fx_slot->raw_buf = 0;
    }
    fx_slot->seq_table = 0;
}
