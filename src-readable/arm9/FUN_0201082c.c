// FUN_0201082c - readable. matched: src/arm9/FUN_0201082c.c
/* Stop an archive stream player immediately or trigger a timed volume fade-out. */
#include <psz_sdk_arm_v2.h>

void NNSi_SndArcStrmStopImpl(NnsV2SndArcStrmPlayer *strm_player, u32 fade_frames)
{
    if (!strm_player->start_flag) {
        NNSi_SndArcStrmShutdown(strm_player);
        return;
    }
    if (!fade_frames) {
        NNSi_SndArcStrmShutdown(strm_player);
        return;
    }
    NNSi_SndFaderSet(&strm_player->fader, 0, fade_frames);
    NNS_V2_STRM_PLAYER_FLAGS_WORD(strm_player) |= NNS_SND_STRM_FLAG_FADEOUT;
    strm_player->fade_counter = 0;
}
