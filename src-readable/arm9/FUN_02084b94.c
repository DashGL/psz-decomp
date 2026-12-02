// FUN_02084b94 - readable. matched: src/arm9/FUN_02084b94.c
/* Reset a PartyIdHolder's vtable and clear its three stored party IDs. */
#include <psz_gameplay_v3.h>

PartyIdHolder *PartyIdHolder_Dtor(PartyIdHolder *holder)
{
    holder->vtable = g_PartyIdHolderVtbl;
    PartyIdHolder_Reset(holder);
    return holder;
}
