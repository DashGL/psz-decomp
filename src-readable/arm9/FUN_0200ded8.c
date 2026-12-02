// FUN_0200ded8 - readable. matched: src/arm9/FUN_0200ded8.c
/* Unlink a stopped sequence player from its handle, owner, heap, and priority list, returning it to the free list. */
#include <psz_sdk_arm.h>

void NNSi_SndPlayerShutdownSeq(NnsSndSeqPlayer *seq_player)
{
    NnsSndHandle *attached_handle = seq_player->handle;
    NnsSndPlayerSlot *owner_slot;
    NnsSndPlayerHeap *player_heap;

    if (attached_handle) {
        attached_handle->player = 0;
        seq_player->handle = 0;
    }
    owner_slot = seq_player->owner;
    NNS_FndRemoveListObject(&owner_slot->player_list, seq_player);
    seq_player->owner = 0;
    player_heap = seq_player->heap;
    if (player_heap) {
        NNS_FndAppendListObject(&owner_slot->heap_list, player_heap);
        seq_player->heap->seq_player = 0;
        seq_player->heap = 0;
    }
    NNS_FndRemoveListObject(&g_NnsSndSeqPlayerPrioList, seq_player);
    NNS_FndAppendListObject(&g_NnsSndSeqPlayerFreeList, seq_player);
    seq_player->status = NNS_SND_PLAYER_STATUS_STOP;
}
