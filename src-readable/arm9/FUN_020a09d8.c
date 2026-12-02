// FUN_020a09d8 - readable. matched: src/arm9/FUN_020a09d8.c
/* Copy a 3D fixed-point anchor position into a stage anchor object. */
#include <psz_hud_sys.h>

void StageAnchorObj_SetPos(StageAnchorObj *anchor_obj, const VecFx32 *src_pos)
{
    anchor_obj->anchor_pos = *src_pos;
}
