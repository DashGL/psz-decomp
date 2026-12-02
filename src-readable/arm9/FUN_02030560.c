// FUN_02030560 - readable. matched: src/arm9/FUN_02030560.c
/* Look up the stage object's land record table and fetch its indexed land entry. */
#include <psz_stage_col.h>

u32 StageObjBase_GetLandEntry(StageObjBase *stage_obj)
{
    void *land_rec = LandTable_GetRecord(stage_obj->land_table_id);
    return StageObj_GetLandRecord(land_rec, stage_obj->land_entry_idx);
}
