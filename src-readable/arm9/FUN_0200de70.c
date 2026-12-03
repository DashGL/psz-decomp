// FUN_0200de70 - readable. matched: src/arm9/FUN_0200de70.c
/* Allocate a free sequence player or preempt the lowest-priority active one if priority allows. */
#include "psz_sdk_arm_v4.h"

NnsV4SndSeqPlayerNode *NNSi_SndPlayerAllocSeqPlayer(s32 priority)
{
    NnsV4SndSeqPlayerNode *seq_node = NNS_V4_FndGetNextListObject(g_NnsV4SndFreeSeqList, 0);

    if (!seq_node) {
        seq_node = NNS_V4_FndGetNextListObject(g_NnsV4SndPrioSeqList, 0);
        if (priority < SDK_V4_S32(seq_node->prio))
            return 0;
        NNS_V4_SndPlayerForceStopSeq(seq_node);
    }
    NNS_V4_FndRemoveListObject(g_NnsV4SndFreeSeqList, seq_node);
    seq_node->prio = SDK_V4_U8(priority);
    NNS_V4_SndPlayerInsertPrioList(seq_node);
    return seq_node;
}
