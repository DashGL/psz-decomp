// FUN_02070f94 - readable. matched: src/arm9/FUN_02070f94.c
/* Advance through cumulative key durations until the accumulated span exceeds the target time. */
#include <psz_gameplay_v4.h>

s32 FieldAnimTrack_FindKeyIndex(FieldAnimTrack *track)
{
    s32 key_idx = 0;
    s32 elapsed = track->table->durations[0];

    while (track->target_time >= elapsed) {
        key_idx++;
        elapsed += track->table->durations[key_idx];
    }
    return key_idx;
}
