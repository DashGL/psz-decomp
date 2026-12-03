// FUN_0204a794 - readable. matched: src/arm9/FUN_0204a794.c
/* Update billboard trig from the active camera, step all effect nodes, prune finished ones (deferring type 3), and rotate history. */
#include "psz_game_v9.h"

#ifdef __cplusplus
extern "C" {
#endif

void FxManager_StepAndPrune(G9FxManager *mgr)
{
    G9SceneCamMgr *cam_mgr = G9_AS_SCENE_CAM_MGR(g_G9ModelMgr);
    if (cam_mgr) {
        G9CamAngles *cam = G9_AS_CAM_ANGLES(cam_mgr->cameras[cam_mgr->active_cam_idx]);
        if (cam) {
            s32 trig_idx = G9_AS_U16(G9_ANGLE_FULL_TURN - cam->pitch_angle);
            trig_idx >>= 4;
            mgr->pitch_sin = g_G9TrigTable[trig_idx * 2];
            mgr->pitch_cos = g_G9TrigTable[trig_idx * 2 + 1];
            trig_idx = cam->yaw_angle >> 4;
            mgr->yaw_sin = g_G9TrigTable[trig_idx * 2];
            mgr->yaw_cos = g_G9TrigTable[trig_idx * 2 + 1];
        }
    }
    G9FxMgr_PreStep(mgr);
    G9FxPendingDel *pending = 0;
    G9FxListNode *node = mgr->head;
    while (node) {
        if (node->StepAndCheckDone()) {
            G9FxListNode *finished = node;
            G9FxListNode *next_node = node->next;
            if (node != next_node)
                node = next_node;
            else
                node = next_node->next;
            if (finished->fx_type != G9_FX_DEFER_TYPE) {
                G9FxMgr_UnlinkNode(mgr, finished);
                if (finished)
                    G9FxNode_Destroy(finished);
            } else {
                G9FxPendingDel *entry = G9_AS_FX_PENDING(psz_new(G9_FX_PENDING_NODE_SIZE));
                if (entry) {
                    entry->item = finished;
                    entry->next = pending;
                    pending = entry;
                }
            }
        } else {
            node = node->next;
            if (G9_AS_U32(node) & G9_FX_NODE_TAG_MASK)
                node = 0;
        }
    }
    while (pending) {
        G9FxPendingDel *entry = pending;
        G9FxListNode *finished = entry->item;
        pending = entry->next;
        if (entry)
            psz_delete(entry);
        G9FxMgr_UnlinkNode(mgr, finished);
        if (finished)
            G9FxNode_Destroy(finished);
    }
    for (s32 slot_idx = 0; slot_idx < G9_FX_HISTORY_SLOTS; slot_idx++) {
        mgr->prev_ids[slot_idx] = mgr->curr_ids[slot_idx];
        mgr->curr_ids[slot_idx] = ~0u;
    }
}

#ifdef __cplusplus
}
#endif
