// FUN_0200dcf8 - readable. matched: src/arm9/FUN_0200dcf8.c
/* Pop and clear an available sound player heap from the player slot and bind it to a sequence player. */
#include <psz_sdk_arm_v2.h>

void *NNSi_SndPlayerAllocSeqPlayer(u32 player_no, NnsV2SndSeqPlayer *seq_player)
{
    NnsV2FndList *heap_list = &g_NnsSndPlayerTable[player_no].heap_list;
    NnsV2SndPlayerHeap *player_heap = NNS_FndGetNextListObject(heap_list, 0);

    if (!player_heap)
        return 0;
    NNS_FndRemoveListObject(heap_list, player_heap);
    player_heap->player = seq_player;
    seq_player->heap = player_heap;
    NNS_SndHeapClear(player_heap->snd_heap);
    return player_heap->snd_heap;
}
