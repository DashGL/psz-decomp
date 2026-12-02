// FUN_0203068c - readable. matched: src/arm9/FUN_0203068c.c
/* Map a stage object child sub-ID below 128 into the 0x204-based ID space, else sentinel. */
#include <psz_stage_ext.h>

u32 StageObj_GetMappedSubId(StageObjExt *stage_obj)
{
    StageObjChildData *child_info = stage_obj->child_data;
    u32 raw_id = child_info->sub_id;
    if (raw_id < STAGE_OBJ_CHILD_ID_MAX)
        return raw_id + STAGE_OBJ_CHILD_ID_BASE;
    return STAGE_EXT_SENTINEL_NONE;
}
