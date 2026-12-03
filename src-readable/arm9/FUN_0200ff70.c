// FUN_0200ff70 - readable. matched: src/arm9/FUN_0200ff70.c
/* Allocate a player, load bank and sequence files, start playback, and configure volume/priority/seqNo. */
#include "psz_sdk_arm_v4.h"

s32 NNSi_SndArcPlayerStartSeqEx(void *handle, u32 player_no, u32 bank_no, u32 prio,
                                NnsV4SndSeqArcEntryInfo *seq_info, u32 seq_no)
{
    NnsV4SndSeqDataHeader *seq_data;
    void *bank_data;
    NnsV4SndSeqPlayer *seq_player = NNS_V4_SndPlayerAllocSeq(handle, player_no, prio);
    u32 heap_handle;

    if (!seq_player)
        return 0;
    heap_handle = NNS_V4_SndPlayerCreateHeap(player_no, seq_player);
    if (NNS_V4_SndArcLoadBankFile(bank_no, NNS_V4_SND_LOAD_BANK_FLAG, heap_handle, 0, &bank_data)) {
        NNS_V4_SndPlayerFreeSeq(seq_player);
        return 0;
    }
    if (NNS_V4_SndArcLoadSeqFile(seq_no, NNS_V4_SND_LOAD_SEQ_FLAG, heap_handle, 0, &seq_data)) {
        NNS_V4_SndPlayerFreeSeq(seq_player);
        return 0;
    }
    NNSi_SndPlayerStartSeq(seq_player, SDK_V4_ADD_BYTES(seq_data, seq_data->data_offset), 0, bank_data);
    NNS_V4_SndPlayerSetVolume(handle, seq_info->volume);
    NNS_V4_SndPlayerSetChannelPrio(handle, seq_info->channel_prio);
    NNS_V4_SndPlayerSetSeqNo(handle, seq_no);
    return 1;
}
