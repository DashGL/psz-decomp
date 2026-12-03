// FUN_020c1d7c - readable. matched: src/arm9/FUN_020c1d7c.c
/* Start or update playback of a sound stream in one of 3 audio slots unless muted or gain scales to zero. */
#include "psz_game_v10.h"

void AudioMgr_PlayStreamSlot(int archive, int sound_id, int gain, u32 fade_param, int heap)
{
    G10_AudioSelectHeap(heap);
    if (G10_AudioMgrPtr->muted)
        return;
    {
        int scaled_gain = G10_AudioScaleGain(gain);
        if (scaled_gain) {
            int slot_idx = -1;
            int idx;
            for (idx = 0; idx < G10_AUDIO_SLOT_COUNT; idx++) {
                int existing_id = G10_AudioMgrPtr->slots[idx].sound_id;
                if (existing_id == sound_id) {
                    slot_idx = idx;
                    break;
                }
            }
            if (slot_idx < 0) {
                for (idx = 0; idx < G10_AUDIO_SLOT_COUNT; idx++) {
                    int active = !!(G10_AudioMgrPtr->slots[idx].handle);
                    if (G10_IS_ZERO(active)) {
                        slot_idx = idx;
                        break;
                    }
                }
            }
            if (slot_idx >= 0) {
                G10AudioSlot *slot = &G10_AudioMgrPtr->slots[slot_idx];
                int active = !!(slot->handle);
                if (G10_IS_ZERO(active)) {
                    if (!G10_AudioStartHandle(&slot->handle, archive, sound_id))
                        return;
                    slot->sound_id = sound_id;
                }
                slot->state = G10_AUDIO_STATE_PLAYING;
                G10_AudioSetGain(&slot->handle, scaled_gain);
                G10_AudioSetParam(&slot->handle, G10_AUDIO_MAX_VOL_PARAM, fade_param);
            }
        }
    }
}
