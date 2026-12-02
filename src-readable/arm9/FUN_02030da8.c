// FUN_02030da8 - readable. matched: src/arm9/FUN_02030da8.c
/* Pack the current 3-byte global area coordinate and the stage object's network slot ID into out_key. */
#include <psz_stage_col.h>

void StageObj_GetNetKey(StageNetKey *out_key, StageObjNetRef *obj_ref)
{
    StageAreaGlobal *area_glob = g_StageAreaGlobal;
    s8 *coord_src = area_glob->coord;
    u8 slot_id = obj_ref->sub_info->net_slot_id;
    s8 coord2 = coord_src[2];
    s8 coord1 = coord_src[1];
    s8 coord0 = coord_src[0];

    out_key->coord[0] = coord0;
    out_key->coord[1] = coord1;
    out_key->coord[2] = coord2;
    out_key->net_slot_id = slot_id;
}
