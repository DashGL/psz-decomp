// FUN_0200db90 - readable. matched: src/arm9/FUN_0200db90.c
/* Allocate and bind a sequence player to a sound handle, preempting within the player's playable limit if needed. */
#include "psz_sdk_arm_v4.h"

NnsV4SndSeqPlayer *NNSi_SndPlayerAllocSeqPlayerEx(void *handle_ptr, u32 player_no, s32 priority)
{
    NnsV4SndHandle *handle = handle_ptr;
    NnsV4SndPlayer *player = &g_NnsV4SndPlayers[player_no];
    NnsV4SndSeqPlayer *seq_player = handle->player;

    if (seq_player)
        NNS_V4_SndHandleReleaseSound(handle);
    if (player->player_list.num_objects >= player->playable_limit) {
        seq_player = NNS_V4_FndGetNextListObject(player, 0);
        if (!seq_player)
            return 0;
        if (priority < SDK_V4_S32(seq_player->prio))
            return 0;
        NNS_V4_SndPlayerForceStopSeq(seq_player);
    }
    seq_player = NNSi_SndPlayerAllocSeqPlayer(priority);
    if (!seq_player)
        return 0;
    NNS_V4_SndPlayerInsertPlayerLst(player, seq_player);
    seq_player->handle = handle;
    handle->player = seq_player;
    return seq_player;
}
