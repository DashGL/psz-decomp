// FUN_02035880 - readable. matched: src/arm9/FUN_02035880.c
/* Look up an enemy animation handle from the cache, attach it to an actor record slot, and set speed. */
#include <psz_stage_v4.h>

void StageActorTable_BindSlotAnim(StageActorTableV4 *tbl, s32 rec_idx, s32 anim_slot, s32 sub_idx, s32 speed)
{
    void *model;
    void *res_mgr = g_ResMgrV4;
    StageActorRecordV4 *tbl_base = tbl->records;
    StageActorRecordV4 *rec = &tbl_base[rec_idx];
    s8 *species;
    model = rec->model_obj;
    species = *tbl->species_ptr;
    rec->anim_slots[anim_slot].res_id = EnemyResourceCache_GetResIdV4(g_StageSubMgrV4, *species, anim_slot, sub_idx);
    ResMgr_AttachAnimByHandleV4(res_mgr, model, rec->anim_slots[anim_slot].res_id);
    rec->anim_slots[anim_slot].flags |= 1;
    Model3D_SetAnimSpeedV4(model, anim_slot, speed);
}
