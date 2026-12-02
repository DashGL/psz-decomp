// FUN_02040b30 - readable. matched: src/arm9/FUN_02040b30.c
/* Reset a five-word stage track state block to sentinel indices and zeroed flags. */
#include <psz_stage_ext.h>

void StageTrackState_Reset(StageTrackState5 *track_state)
{
    track_state->slot_a = STAGE_EXT_SENTINEL_NONE;
    track_state->slot_b = STAGE_EXT_SENTINEL_NONE;
    track_state->flags_c = 0;
    track_state->slot_d = STAGE_EXT_SENTINEL_NONE;
    track_state->flags_e = 0;
}
