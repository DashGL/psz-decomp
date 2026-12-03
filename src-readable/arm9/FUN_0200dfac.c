// FUN_0200dfac - readable. matched: src/arm9/FUN_0200dfac.c
/* Update a sequence player's priority and re-insert it in sorted order across active lists. */
#include <psz_sdk_arm_v2.h>

void NNSi_SndPlayerSetSeqPlayerPriority(NnsV2SndSeqPlayer *seq_player, u32 new_prio)
{
    NnsV2FndList *attached_list = seq_player->player_list;

    if (attached_list) {
        NNS_FndRemoveListObject(attached_list, seq_player);
        seq_player->player_list = 0;
    }
    NNS_FndRemoveListObject(&g_NnsSndPrioList, seq_player);
    seq_player->prio = NNS_V2_U8(new_prio);
    if (attached_list)
        NNSi_SndPlayerInsertPlayerList(attached_list, seq_player);
    NNSi_SndPlayerInsertPrioList(seq_player);
}
