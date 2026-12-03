// FUN_0200d6b8 - readable. matched: src/arm9/FUN_0200d6b8.c
/* Allocate a player heap block from a sound heap, initialize it, and attach it to a player slot. */
#include <psz_sdk_arm_v3.h>

s32 NNS_SndPlayerCreateHeap(s32 player_no, void *heap, u32 size)
{
    NnsV3SndPlayerHeapNode *node = NNS_SndHeapAlloc(heap, size + NNS_V3_SND_PLAYER_HEAP_HDR_SZ, g_NnsSndPlayerHeapFreeCb, 0, 0);
    void *sub_heap;

    if (!node)
        return 0;
    node->player = 0;
    node->player_no = player_no;
    node->snd_heap = 0;
    sub_heap = NNS_SndHeapCreate(node + 1, size);
    if (!sub_heap)
        return 0;
    node->snd_heap = sub_heap;
    NNS_FndAppendListObject(&g_NnsSndPlayerSlots[player_no].heap_list, node);
    return 1;
}
