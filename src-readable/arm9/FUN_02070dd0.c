// FUN_02070dd0 - readable. matched: src/arm9/FUN_02070dd0.c
/* Start BGM sequencer playback at a segment index and phase (0..5), submitting the track ID. */
#include <psz_gameplay_v5.h>

void BgmSequencer_StartPhase(BgmSequencer *seq, s32 seg_idx, u32 next_phase)
{
    if (seq->track_desc) {
        if (seg_idx >= seq->track_desc->segment_count)
            seq->segment_idx = 0;
        else
            seq->segment_idx = seg_idx;
        seq->group_idx = BgmSequencer_FindGroup(seq);
        seq->phase = next_phase;
        switch (next_phase) {
        case 0:
            break;
        case 1:
            seq->active_track = seq->track_desc->phase1_base + seq->segment_idx;
            break;
        case 2:
            seq->active_track = seq->track_desc->phase2_base + seq->segment_idx;
            break;
        case 3:
            seq->active_track = seq->track_desc->phase3_base + seq->group_idx;
            break;
        case 4:
            seq->active_track = seq->track_desc->phase4_base + seq->group_idx;
            break;
        case 5:
            seq->active_track = seq->track_desc->phase5_track;
            break;
        }
        AudioBgm_PlayTrack(seq->active_track, BGM_PLAY_PRIORITY);
    }
}
