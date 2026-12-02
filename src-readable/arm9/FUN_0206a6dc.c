// FUN_0206a6dc - readable. matched: src/arm9/FUN_0206a6dc.c
/* Resolve a sound bank instrument entry offset to an absolute pointer under the sound mutex. */
#include <psz_nns_g3d.h>

u32 SND_GetBankEntry(const SndBankData *bank, u32 entry_idx)
{
    u32 entry_addr;

    SND_LockMutex();
    entry_addr = bank->entry_offsets[entry_idx];
    if (entry_addr) {
        if (entry_addr < SND_MAIN_RAM_START)
            entry_addr = NNS3D_PTR_ADD_BYTES(bank, entry_addr);
    } else
        entry_addr = 0;
    SND_UnlockMutex();
    return entry_addr;
}
