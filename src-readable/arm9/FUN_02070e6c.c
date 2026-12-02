// FUN_02070e6c - readable. matched: src/arm9/FUN_02070e6c.c
/* Advance the BGM sequencer through its active playback phases and handle pending stop transitions. */
#include <psz_gameplay_v5.h>

void BgmSequencer_AdvancePhase(BgmSequencer *seq)
{
    s32 seg_sum;
    s32 grp_step;

    if (GP5_IN_RANGE_U32(seq->phase, 3, 1)) {
        if (seq->group_idx == seq->track_desc->group_count - 1)
            seq->segment_idx = 0;
        else {
            seg_sum = 0;
            grp_step = 0;
            while (grp_step <= seq->group_idx) {
                seg_sum += seq->track_desc->group_lengths[grp_step];
                ++grp_step;
            }
            seq->segment_idx = seg_sum;
        }
    }
    if (seq->stop_requested && GP5_IN_RANGE_U32(seq->phase, 1, 1)) {
        seq->phase = 6;
        seq->active_track = seq->track_desc->phase6_track;
        seq->playing_flag = 0;
        seq->segment_idx = 0;
        return;
    }
    switch (seq->phase) {
    case 1:
        if (seq->track_desc->phase3_base != -1) {
            seq->phase = 3;
            seq->active_track = seq->track_desc->phase3_base + seq->group_idx;
            return;
        }
        seq->phase = 2;
        if (++seq->segment_idx >= seq->track_desc->segment_count)
            seq->segment_idx = 0;
        seq->active_track = seq->track_desc->phase2_base + seq->segment_idx;
        return;
    case 2:
        if (seq->track_desc->phase4_base != -1) {
            seq->phase = 4;
            seq->active_track = seq->track_desc->phase4_base + seq->group_idx;
            return;
        }
        seq->phase = 1;
        if (++seq->segment_idx >= seq->track_desc->segment_count)
            seq->segment_idx = 0;
        seq->active_track = seq->track_desc->phase1_base + seq->segment_idx;
        return;
    case 3:
        seq->phase = 2;
        seq->active_track = seq->track_desc->phase2_base + seq->segment_idx;
        return;
    case 4:
    case 7:
        seq->phase = 1;
        seq->active_track = seq->track_desc->phase1_base + seq->segment_idx;
        return;
    case 6:
        seq->phase = 5;
        seq->active_track = seq->track_desc->phase5_track;
        return;
    case 5:
        seq->phase = 7;
        seq->active_track = seq->track_desc->phase7_track;
        return;
    }
}
