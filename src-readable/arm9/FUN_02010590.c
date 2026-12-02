// FUN_02010590 - readable. matched: src/arm9/FUN_02010590.c
/* Detach an archive stream player from its handle and clear its active/play/start flags. */
#include <psz_sdk_arm.h>

void NNSi_SndArcStrmFree(NnsSndArcStrmPlayer *strm_player)
{
    if (strm_player->handle) {
        strm_player->handle->player = 0;
        strm_player->handle = 0;
    }
    strm_player->state.bits.active_flag = 0;
    strm_player->state.bits.start_flag = 0;
    strm_player->state.bits.play_flag = 0;
}
