// FUN_020b2e5c - readable. matched: src/arm9/FUN_020b2e5c.c
/* Register (mode 0) or remove with sound effect (mode 1) a stage barrier's active collision volume. */
#include <psz_ui_v6.h>

void StageBarrierObj_SetActiveMode(StageBarrierAltObj *barrier, s32 active_mode)
{
    s32 col_desc[9];
    VecFx32 guid_reg;
    VecFx32 guid_sfx;

    switch (active_mode) {
    case 0: {
        StageBarrierMesh *mesh = UiV6_StageObjGetMesh(barrier);
        if (mesh) {
            UiV6_StageObjGetGuid(&guid_reg, barrier);
            if (UiV6_StageColBuildDesc(col_desc, mesh->mesh_data, &guid_reg, barrier->desc->col_param)) {
                void *col_mgr = UiV6_StageColMgrGet();
                if (col_mgr)
                    barrier->col_handle = UiV6_StageColRegister(col_mgr, col_desc);
            }
        }
        break;
    }
    case 1: {
        void *col_mgr;
        if (!UiV6_IsFieldAudioMuted()) {
            UiV6_StageObjGetGuid(&guid_sfx, barrier);
            UiV6_SpawnStageFxAt(0, STAGE_BARRIER_SFX_ID, &guid_sfx);
        }
        col_mgr = UiV6_StageColMgrGet();
        if (col_mgr) {
            UiV6_StageColRemove(col_mgr, barrier->col_handle);
            barrier->col_handle = -1;
        }
        break;
    }
    }
}
