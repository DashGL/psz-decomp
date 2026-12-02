// FUN_02080b10 - readable. matched: src/arm9/FUN_02080b10.c
/* Clear the slot's registered flag and resolve its .rel sequence table from the raw buffer. */
#include <psz_gameplay_v2.h>

void ActorFxSlot_BindRelTable(ActorFxSlot *fx_slot)
{
    if (fx_slot) {
        fx_slot->registered = 0;
        fx_slot->seq_table = Gp2_RelResolveTable(fx_slot->raw_buf);
    }
}
