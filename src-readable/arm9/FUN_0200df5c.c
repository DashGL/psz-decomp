// FUN_0200df5c - readable. matched: src/arm9/FUN_0200df5c.c
/* Destroy a player heap's backing sound heap and unlink it from its sequence player or player slot. */
#include <psz_sdk_arm.h>

void NNSi_SndPlayerDestroyHeap(NnsSndPlayerHeap *player_heap)
{
    NnsSndHeap *snd_heap = player_heap->snd_heap;
    NnsSndSeqPlayer *owner_seq;

    if (!snd_heap)
        return;
    NNS_SndHeapDestroy(snd_heap);
    owner_seq = player_heap->seq_player;
    if (owner_seq) {
        owner_seq->heap = 0;
        return;
    }
    NNS_FndRemoveListObject(&g_NnsSndPlayerTable[player_heap->player_no].heap_list, player_heap);
}
