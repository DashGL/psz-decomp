// FUN_02030d98 - readable. matched: src/arm9/FUN_02030d98.c
/* Normalize an enable flag to 0 or 1 and store it on the stage object child. */
#include <psz_stage_col.h>

void StageObjChild_SetEnabled(StageObjChild *child_obj, int enabled)
{
    child_obj->enabled = (enabled != 0);
}
