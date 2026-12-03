// FUN_0200d978 - readable. matched: src/arm9/FUN_0200d978.c
/* Initialize the sequence player free/priority lists, 16 sequence players, and 32 player slots. */
#include <psz_sdk_arm_v3.h>

u32 NNSi_SndPlayerInit(void)
{
    s32 idx;
    NnsV3SndSeqPlayerSlot *seq_player;
    NnsV3SndPlayerSlot *slot;
    u32 list_status = 0;

    NNS_FndInitList(&g_NnsSndSeqPlayerPrioList, 20);
    NNS_FndInitList(&g_NnsSndSeqPlayerFreeList, 20);
    seq_player = g_NnsSndSeqPlayerPool;
    for (idx = 0; idx < NNS_V3_SND_SEQ_PLAYER_COUNT; idx++, seq_player++) {
        seq_player->active_flag = 0;
        seq_player->player_no = SDK_V3_U8(idx);
        NNS_FndAppendListObject(&g_NnsSndSeqPlayerFreeList, seq_player);
    }
    slot = g_NnsSndPlayerSlots;
    for (idx = 0; idx < NNS_V3_SND_PLAYER_SLOT_COUNT; idx++, slot++) {
        NNS_FndInitList(&slot->player_list, 12);
        list_status = NNS_FndInitList(&slot->heap_list, 0);
        slot->volume = NNS_V3_SND_PLAYER_INIT_VOL;
        slot->playable_count = 1;
        slot->allocatable_channels = 0;
    }
    return list_status;
}
