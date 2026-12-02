// FUN_02030658 - readable. matched: src/arm9/FUN_02030658.c
/* Update a stage object's world position and propagate it to its collider pair. */
#include <psz_stage_v2.h>

void StageObj_SetPosition(StageObjV2 *stage_obj, const VecFx32 *new_pos)
{
    stage_obj->pos = *new_pos;
    if (stage_obj->col_pair)
        StageColPair_SetPosition(stage_obj->col_pair, new_pos);
}
