// FUN_0200fe0c - readable. matched: src/arm9/FUN_0200fe0c.c
/* Configure all 32 sound archive sequence players and optionally allocate their player heaps. */
#include <psz_sdk_arm_v3.h>

s32 NNS_SndArcPlayerSetup(void *heap)
{
    NNS_V3_SND_ARC_GET_CURRENT_VOID();
    for (s32 player_no = 0; player_no < NNS_V3_SND_PLAYER_SLOT_COUNT; player_no++) {
        NnsV3SndArcPlayerInfo *info = NNS_SndArcGetPlayerInfo(player_no);
        if (info) {
            NNS_SndPlayerSetPlayableSeqCount(player_no, info->seq_max);
            NNS_SndPlayerSetAllocatableChannel(player_no, info->alloc_ch_bit_flag);
            if (info->heap_size && heap) {
                for (s32 heap_idx = 0; heap_idx < info->seq_max; heap_idx++) {
                    if (!NNS_SndPlayerCreateHeap(player_no, heap, info->heap_size))
                        return 0;
                }
            }
        }
    }
    return 1;
}
