// FUN_02084bc4 - readable. matched: src/arm9/FUN_02084bc4.c
/* Invalidate all three stored ID fields on a PartyIdHolder by setting them to -1. */
#include <psz_gameplay_v3.h>

void PartyIdHolder_Reset(PartyIdHolder *holder)
{
    holder->id_a = PARTY_FLAG_NONE;
    holder->id_b = PARTY_FLAG_NONE;
    holder->id_c = PARTY_FLAG_NONE;
}
