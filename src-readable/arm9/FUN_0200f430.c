// FUN_0200f430 - readable. matched: src/arm9/FUN_0200f430.c
/* Load every seq, bank, wave-archive, or seq-archive entry in an SDAT sound group into a sound heap. */
#include "psz_sdk_arm_v4.h"

s32 NNS_SndArcLoadGroup(u32 group_no, u32 snd_heap)
{
    NnsV4SndArcGroupInfo *group = NNS_V4_SndArcGetGroupInfo(group_no);
    u32 item_idx;

    if (!group)
        return 1;
    for (item_idx = 0; item_idx < group->count; item_idx++) {
        NnsV4SndArcGroupItem *item = &group->items[item_idx];
        switch (item->type) {
        case NNS_V4_SND_GROUP_SEQ: {
            s32 load_err = NNS_V4_SndArcLoadSeqFile(item->index, item->load_flag, snd_heap, 1, 0);
            if (load_err)
                return load_err;
            break;
        }
        case NNS_V4_SND_GROUP_SEQARC: {
            s32 load_err = NNS_V4_SndArcLoadSeqArcEx(item->index, item->load_flag, snd_heap, 1, 0);
            if (load_err)
                return load_err;
            break;
        }
        case NNS_V4_SND_GROUP_BANK: {
            s32 load_err = NNSi_SndArcLoadBankEx(item->index, item->load_flag, snd_heap, 1, 0);
            if (load_err)
                return load_err;
            break;
        }
        case NNS_V4_SND_GROUP_WAVEARC: {
            s32 load_err = NNS_V4_SndArcLoadWaveArcEx(item->index, item->load_flag, snd_heap, 1, 0);
            if (load_err)
                return load_err;
            break;
        }
        }
    }
    return 0;
}
