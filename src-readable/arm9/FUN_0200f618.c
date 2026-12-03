// FUN_0200f618 - readable. matched: src/arm9/FUN_0200f618.c
/* Load an SDAT bank and up to four associated wave archives (including single-load waves) and assign them. */
#include "psz_sdk_arm_v4.h"

u32 NNSi_SndArcLoadBankEx(u32 bank_no, u32 load_flags, u32 snd_heap, u32 use_cache, void **out_bank)
{
    NnsV4SndArcBankInfo *bank_info = NNS_V4_SndArcGetBankInfo(bank_no);
    void *bank_data, *wave_arc;
    u32 err_code;
    s32 slot_idx;

    if (!bank_info)
        return NNS_V4_SND_ERR_INVALID_BANK;
    if (load_flags & NNS_V4_SND_ARC_LOAD_BANK) {
        bank_data = NNS_V4_SndArcLoadBankData(bank_info->file_id, snd_heap, use_cache);
        if (!bank_data)
            return NNS_V4_SND_ERR_LOAD_BANK;
    } else
        bank_data = NNS_V4_SndArcGetFileAddress(bank_info->file_id);
    for (slot_idx = 0; slot_idx < 4; slot_idx++) {
        NnsV4SndArcWaveArcInfo *wave_info;
        if (bank_info->wave_arc_no[slot_idx] == NNS_V4_SND_ARC_INVALID_WAVE)
            continue;
        wave_info = NNS_V4_SndArcGetWaveArcInfo(bank_info->wave_arc_no[slot_idx]);
        if (!wave_info)
            return NNS_V4_SND_ERR_INVALID_WAVEARC;
        err_code = NNS_V4_SndArcLoadWaveArcEx(bank_info->wave_arc_no[slot_idx], load_flags, snd_heap, use_cache, &wave_arc);
        if (err_code)
            return err_code;
        if ((wave_info->flags & 1) && (load_flags & NNS_V4_SND_ARC_LOAD_WAVE))
            if (!NNS_V4_SndArcLoadSingleWaves(wave_arc, bank_data, slot_idx, wave_info->file_id, snd_heap))
                return NNS_V4_SND_ERR_LOAD_SINGLE_WAVE;
        if (bank_data && wave_arc)
            NITRO_V4_SndAssignWaveArc(bank_data, slot_idx, wave_arc);
    }
    if (out_bank)
        *out_bank = bank_data;
    return 0;
}
