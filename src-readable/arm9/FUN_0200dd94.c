// FUN_0200dd94 - readable. matched: src/arm9/FUN_0200dd94.c
/* Insert a sequence player into a player list ordered by ascending playback priority. */
#include <psz_sdk_arm_v2.h>

void *NNSi_SndPlayerInsertPlayerList(NnsV2FndList *player_list, NnsV2SndSeqPlayer *seq_player)
{
    NnsV2SndSeqPlayer *cursor = NNS_FndGetNextListObject(player_list, 0);
    void *inserted;

    while (cursor) {
        if (seq_player->prio < cursor->prio)
            break;
        cursor = NNS_FndGetNextListObject(player_list, cursor);
    }
    inserted = NNS_FndInsertListObject(player_list, cursor, seq_player);
    seq_player->player_list = player_list;
    return inserted;
}
