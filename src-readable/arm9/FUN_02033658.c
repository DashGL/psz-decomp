// FUN_02033658 - readable. matched: src/arm9/FUN_02033658.c
/* Resolve a sound ID to its bank/entry pair and play it on the default audio channel. */
#include <psz_stage_v2.h>

void StageAudio_PlayById(void *emitter, void *play_cfg, u32 sound_id)
{
    StagePair16 sound_pair;
    AudioTable_ResolvePair(&sound_pair, AudioTable_GetInstance(), sound_id, 0);
    AudioPlayer_PlayPair(emitter, play_cfg, sound_pair.first, sound_pair.second, STAGE_V2_HANDLE_NONE);
}
