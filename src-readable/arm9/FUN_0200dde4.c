// FUN_0200dde4 - readable. matched: src/arm9/FUN_0200dde4.c
/* Insert a sequence player into the global active list sorted in ascending priority order. */
#include <psz_sdk_arm.h>

void NNSi_SndPlayerInsertPrioList(NnsSndSeqPlayer *seq_player)
{
    NnsSndSeqPlayer *cursor = NNS_FndGetNextListObject(&g_NnsSndSeqPlayerPrioList, 0);

    while (cursor) {
        if (seq_player->prio < cursor->prio)
            break;
        cursor = NNS_FndGetNextListObject(&g_NnsSndSeqPlayerPrioList, cursor);
    }
    NNS_FndInsertListObject(&g_NnsSndSeqPlayerPrioList, cursor, seq_player);
}
