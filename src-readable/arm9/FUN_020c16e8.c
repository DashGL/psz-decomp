// FUN_020c16e8 - readable. matched: src/arm9/FUN_020c16e8.c
/* Allocate sound archive slot descriptors and per-bank NitroSound sub-heaps. */
#include <psz_engine_v5.h>

void SoundMgr_AllocArchiveBanks(s32 bank_count, const u32 *bank_sizes)
{
    s32 bank_idx;

    if (g_SoundMgrInstance->bank_buffers)
        return;
    g_SoundMgrInstance->archive_slots = psz_new_zeroed(bank_count * SOUND_ARCH_STRIDE);
    g_SoundMgrInstance->bank_count = bank_count;
    g_SoundMgrInstance->bank_buffers = psz_new_zeroed(bank_count * 4);
    g_SoundMgrInstance->bank_heaps = psz_new_zeroed(bank_count * 4);
    g_SoundMgrInstance->bank_states = psz_new_zeroed(bank_count * 4);
    for (bank_idx = 0; bank_idx < bank_count; ++bank_idx) {
        g_SoundMgrInstance->bank_buffers[bank_idx] = psz_new_zeroed(bank_sizes[bank_idx]);
        g_SoundMgrInstance->bank_heaps[bank_idx] =
            NNS_SndHeapCreate(g_SoundMgrInstance->bank_buffers[bank_idx], bank_sizes[bank_idx]);
    }
}
