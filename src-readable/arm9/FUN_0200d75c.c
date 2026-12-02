// FUN_0200d75c - readable. matched: src/arm9/FUN_0200d75c.c
/* Pause or resume every active sequence player on the global priority list. */
#include <psz_sdk_arm.h>

void NNS_SndPlayerPauseAll(u8 pause_flag)
{
    NnsSndSeqPlayer *cur_player = NNS_FndGetNextListObject(&g_NnsSndSeqPlayerPrioList, 0);

    while (cur_player) {
        NnsSndSeqPlayer *next_player = NNS_FndGetNextListObject(&g_NnsSndSeqPlayerPrioList, cur_player);
        NNSi_SndPlayerPause(cur_player, pause_flag);
        cur_player = next_player;
    }
}
