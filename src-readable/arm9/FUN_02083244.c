// FUN_02083244 - readable. matched: src/arm9/FUN_02083244.c
/* Map a percentage progress value into stage descriptor band IDs 4 through 11. */
#include <psz_gameplay_v5.h>

void RoomMap_ApplyProgressBand(void *stage_mgr, s32 progress_pct)
{
    if (progress_pct <= 0)
        StageDesc_SetBand(stage_mgr, 8, 4);
    else if (progress_pct <= 20)
        StageDesc_SetBand(stage_mgr, 8, 5);
    else if (progress_pct <= 40)
        StageDesc_SetBand(stage_mgr, 8, 6);
    else if (progress_pct <= 60)
        StageDesc_SetBand(stage_mgr, 8, 7);
    else if (progress_pct <= 70)
        StageDesc_SetBand(stage_mgr, 8, 8);
    else if (progress_pct <= 90)
        StageDesc_SetBand(stage_mgr, 8, 9);
    else if (progress_pct <= 100)
        StageDesc_SetBand(stage_mgr, 8, 10);
    else
        StageDesc_SetBand(stage_mgr, 8, 11);
}
