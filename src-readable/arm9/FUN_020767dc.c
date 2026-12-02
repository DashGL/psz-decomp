// FUN_020767dc - readable. matched: src/arm9/FUN_020767dc.c
/* Copy a stage sub-object's 3D world position into the output vector. */
#include <psz_action_ui.h>

void StagePosSubObj_CopyPosition(VecFx32 *out_pos, const StagePosSubObj *sub_obj)
{
    *out_pos = sub_obj->position;
}
