// FUN_02031014 - readable. matched: src/arm9/FUN_02031014.c
/* Configure stage spawn origin, allocate bitmask-selected area controllers, build party formation, and create sub-managers. */
#include "psz_game_v9.h"

void StageSession_InitControllers(G9StageSession *session, G9StageInitInput *input)
{
    u16 spawn_yaw;
    VecFx32 spawn_pos;
    u32 counter, slot_idx, ctrl_mask;
    void *obj;
    if (session->spawn_mgr) {
        spawn_yaw = 0;
        if (session->use_custom_spawn) {
            G9SpawnMgr_SetOrigin(session->spawn_mgr, &session->custom_spawn_pos, session->custom_spawn_yaw, 0);
            session->use_custom_spawn = 0;
        } else if (G9GameFlow_GetMainSpawn(g_G9GameFlowCtx, &spawn_pos, &spawn_yaw))
            G9SpawnMgr_SetOrigin(session->spawn_mgr, &spawn_pos, spawn_yaw, 1);
        if (G9GameFlow_GetAltSpawn(g_G9GameFlowCtx, &spawn_pos, &spawn_yaw))
            G9SpawnMgr_SetAltOrigin(session->spawn_mgr, &spawn_pos, spawn_yaw);
    }
    if (input && input->entry_count) {
        session->ctrl_count = input->entry_count;
        counter = 0;
        ctrl_mask = g_G9StageCtrlMasks[G9StageSession_ResolveMask(session, input)];
        for (slot_idx = 0; slot_idx < session->ctrl_count; slot_idx++) {
            if (ctrl_mask & (1u << slot_idx)) {
                G9StageInputEntry *entries = input->entries;
                if (entries[slot_idx].active_id) {
                    obj = psz_new(G9_STAGE_CTRL_SIZE);
                    if (obj)
                        obj = G9StageCtrl_Ctor(obj);
                    session->controllers[slot_idx] = obj;
                    if (obj)
                        G9StageCtrl_Init(obj, &entries[slot_idx], &counter, slot_idx == G9_STAGE_SPECIAL_CTRL_IDX);
                }
            }
        }
    }
    if (session->spawn_mgr)
        G9SpawnMgr_BuildFormation(session->spawn_mgr);
    obj = psz_new(G9_STAGE_SUB_AB_SIZE);
    if (obj)
        obj = G9StageSubA_Ctor(obj);
    session->sub_a = obj;
    if (obj)
        G9StageSubA_Start(obj);
    obj = psz_new(G9_STAGE_SUB_AB_SIZE);
    if (obj)
        obj = G9StageSubB_Ctor(obj);
    session->sub_b = obj;
    if (obj)
        G9StageSubB_Start(obj);
    obj = psz_new(G9_STAGE_SUB_C_SIZE);
    if (obj)
        obj = G9StageSubC_Ctor(obj);
    session->sub_c = obj;
}
