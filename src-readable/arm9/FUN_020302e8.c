// FUN_020302e8 - readable. matched: src/arm9/FUN_020302e8.c
/* Copy 3D position vector from a stage object's child position record. */
#include <psz_stage_v2.h>

VecFx32 *StageObj_GetChildPos(VecFx32 *out_pos, StageObjV2 *stage_obj)
{
    StageObjChildPosRec *rec = stage_obj->child_rec;
    fx32 pos_z = rec->pos.z;
    fx32 pos_y = rec->pos.y;
    fx32 pos_x = rec->pos.x;
    out_pos->x = pos_x;
    out_pos->y = pos_y;
    out_pos->z = pos_z;
    return out_pos;
}
