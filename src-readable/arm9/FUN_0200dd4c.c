// FUN_0200dd4c - readable. matched: src/arm9/FUN_0200dd4c.c
/* Reset playback flags, volume controls, and volume fader state on a NitroSystem sequence player. */
#include <psz_sdk_arm_v2.h>

void NNSi_SndPlayerInitSeqPlayer(NnsV2SndSeqPlayer *seq_player)
{
    seq_player->pause_flag = 0;
    seq_player->start_flag = 0;
    seq_player->prepare_flag = 0;
    seq_player->seq_type = 0;
    seq_player->tempo_ratio = 0;
    seq_player->init_volume = NNS_SND_PLAYER_INIT_VOLUME;
    seq_player->ext_volume = NNS_SND_PLAYER_INIT_VOLUME;
    NNSi_SndFaderInit(&seq_player->fader);
    NNSi_SndFaderSet(&seq_player->fader, NNS_SND_FADER_MAX_VOLUME, 1);
}
