// FUN_0203067c - readable. matched: src/arm9/FUN_0203067c.c
/* Store the stage object's heading angle and propagate it to its collision pair if present. */
#include <psz_stage_col.h>

void StageObjBase_SetHeading(StageObjBase *stage_obj, u16 yaw)
{
    stage_obj->heading = yaw;
    if (stage_obj->col_pair)
        StageColPair_SetHeading(stage_obj->col_pair, yaw);
}
