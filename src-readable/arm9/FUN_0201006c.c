// FUN_0201006c - readable. matched: src/arm9/FUN_0201006c.c
/* Allocate a player, load its bank, and start playback of a sequence archive entry. */
#include "psz_sdk_arm_v4.h"

s32 NNSi_SndArcPlayerStartSeqArc(void *handle, u32 player_no, u32 bank_no, u32 prio,
                                 NnsV4SndSeqArcEntryInfo *entry_info, NnsV4SndSeqDataHeader *seq_arc,
                                 u32 seq_arc_no, u32 entry_index)
{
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
    NNSi_SndPlayerStartSeq(seq_player, SDK_V4_ADD_BYTES(seq_arc, seq_arc->data_offset),
                           entry_info->seq_offset, bank_data);
    NNS_V4_SndPlayerSetVolume(handle, entry_info->volume);
    NNS_V4_SndPlayerSetChannelPrio(handle, entry_info->channel_prio);
    NNS_V4_SndPlayerSetSeqArcNo(handle, seq_arc_no, entry_index);
    return 1;
}
