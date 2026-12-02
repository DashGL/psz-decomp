// FUN_0203020c - readable. matched: src/arm9/FUN_0203020c.c
/* Construct a stage collider host and allocate its optional banner, box, and trigger shapes. */
#include <psz_stage_v5.h>

StageColliderHostV5 *StageColliderHost_CtorV5(StageColliderHostV5 *host, void *parent_ctx, s32 obj_kind)
{
    VecFx32 world_pos;
    StageObjDescV5 *desc;
    void *child;

    StageColliderHost_InitBaseV5(host, parent_ctx);
    STAGE_V5_ASSIGN_VTABLE(host->vtable, g_StageColliderHostVtableV5);
    host->banner = 0;
    host->col_box = 0;
    host->col_trigger = 0;
    StageColliderHost_InitSubV5(&host->state_sub);
    StageColliderHost_GetWorldPosV5(&world_pos, host);
    host->pos = world_pos;
    host->kind = obj_kind;
    host->group_id = host->parent->group_id;
    host->state_idx = STAGE_V5_U8_NONE;
    host->active_flag = 0;

    desc = StageObjDesc_FindV5(host->kind);
    if (STAGE_V5_HAS_FLAG(desc->flags, STAGE_OBJ_FLAG_BANNER)) {
        child = psz_new(STAGE_BANNER_ALLOC_SIZE);
        if (child)
            child = StageBanner_CtorV5(child);
        host->banner = child;
    }
    if (STAGE_V5_HAS_FLAG(desc->flags, STAGE_OBJ_FLAG_COL_BOX)) {
        child = psz_new(STAGE_COL_BOX_ALLOC_SIZE);
        if (child)
            child = ColliderBox_CtorV5(child, &host->pos, host->group_id);
        host->col_box = child;
    }
    if (STAGE_V5_HAS_FLAG(desc->flags, STAGE_OBJ_FLAG_COL_TRIGGER)) {
        child = psz_new(STAGE_COL_TRIGGER_ALLOC_SIZE);
        if (child)
            child = ColliderTrigger_CtorV5(child, &host->pos, host->group_id);
        host->col_trigger = child;
    }
    return host;
}
