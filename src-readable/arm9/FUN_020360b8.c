// FUN_020360b8 - readable. matched: src/arm9/FUN_020360b8.c
/* Invalidate a stage hit record by filling target_id, part_id, and all four flag bytes with -1. */
#include <psz_stage_col.h>

void StageHitRecord_Invalidate(StageHitRecord *hit_rec)
{
    hit_rec->target_id = -1;
    hit_rec->part_id = -1;
    hit_rec->flags[0] = -1;
    hit_rec->flags[1] = -1;
    hit_rec->flags[2] = -1;
    hit_rec->flags[3] = -1;
}
