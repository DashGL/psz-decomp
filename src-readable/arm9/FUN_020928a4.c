// FUN_020928a4 - readable. matched: src/arm9/FUN_020928a4.c
/* Destroy a stage projectile, releasing its collision ID, effect controller, base objects, and memory. */
#include <psz_ui_v4.h>

StageProjectile *StageProjectile_Delete(StageProjectile *proj)
{
    s32 coll_id;

    proj->vtable = g_StageProjVtableMain;
    proj->sub_vtable = g_StageProjVtableSub;
    coll_id = StageObj_GetCollId(proj);
    if (coll_id != STAGE_PROJ_COLL_NONE)
        StageCollMgr_ReleaseId(g_StageCollMgr, coll_id);
    StageEffect_Dtor(proj->effect_ctrl);
    StageSubBase_Dtor(&proj->sub_vtable);
    StageObj_Dtor(proj);
    psz_delete(proj);
    return proj;
}
