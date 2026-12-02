// FUN_0206a6a0 - readable. matched: src/arm9/FUN_0206a6a0.c
/* Return the number of instrument entries stored in a sound bank header. */
#include <psz_nns_g3d.h>

s32 SND_GetBankEntryCount(const SndBankData *bank)
{
    return bank->entry_count;
}
