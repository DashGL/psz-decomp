// FUN_02084ba8 - readable. matched: src/arm9/FUN_02084ba8.c
/* Reset a PartyIdHolder's vtable and stored party IDs, then delete the object. */
#include <psz_gameplay_v3.h>

PartyIdHolder *PartyIdHolder_Delete(PartyIdHolder *holder)
{
    holder->vtable = g_PartyIdHolderVtbl;
    PartyIdHolder_Reset(holder);
    psz_delete(holder);
    return holder;
}
