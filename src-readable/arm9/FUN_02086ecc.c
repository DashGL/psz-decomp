// FUN_02086ecc - readable. matched: src/arm9/FUN_02086ecc.c
/* Update the save-slot cursor index when candidate_idx lies within [0, max_index]. */
#include <psz_gameplay_v2.h>

void SaveSlotCursor_SetIndex(SaveSlotCursor *cursor, s32 candidate_idx)
{
    if (candidate_idx >= 0 && candidate_idx <= cursor->max_index)
        cursor->cur_index = candidate_idx;
}
