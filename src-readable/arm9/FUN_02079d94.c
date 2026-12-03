// FUN_02079d94 - readable. matched: src/arm9/FUN_02079d94.c
/* Handle stage gimmick lifecycle events (0..5): register trigger box, broadcast network trigger, arm timer, fire linked switch, or destroy. */
#include "psz_game_v9.h"

void StageGimmick_HandleEvent(G9StageGimmickObj *gimmick, s32 event_id)
{
    VecFx32 rotated;
    G9TriggerShape9 trig_shape;
    G9GimmickNetPkt net_pkt;
    if (event_id == G9_GIMMICK_EVT_INIT) {
        if (gimmick->spec->gimmick_kind == 0) {
            G9GimmickTrigDesc *trig_desc = G9_AS_GIMMICK_TRIG_DESC(G9Gimmick_GetTriggerDesc(gimmick));
            if (trig_desc) {
                VecFx32 base_dir, world_pos, origin_pos;
                u16 yaw;
                base_dir.x = 0;
                base_dir.y = 0;
                base_dir.z = -FX32_ONE;
                yaw = gimmick->yaw;
                rotated = base_dir;
                G9Vec3_RotateY(&rotated, yaw);
                G9Gimmick_GetWorldPos(&origin_pos, gimmick);
                world_pos.x = origin_pos.x + rotated.x;
                world_pos.y = origin_pos.y + rotated.y;
                world_pos.z = origin_pos.z + rotated.z;
                if (G9Gimmick_BuildTriggerBox(&trig_shape, trig_desc->box_params, &world_pos, yaw)) {
                    void *trig_mgr = G9TriggerMgr_GetInstance();
                    if (trig_mgr)
                        gimmick->trigger_handle = G9TriggerMgr_AddBox(trig_mgr, &trig_shape);
                }
            }
        }
    } else if (event_id == G9_GIMMICK_EVT_SEND_NET) {
        G9ItemKey4 net_key;
        G9Gimmick_BuildNetKey(&net_key, gimmick);
        G9GimmickPkt_Init(&net_pkt, &net_key, 0);
        G9NetMsg_SendHeal(&net_pkt);
        G9GameFlow_NotifyGimmick(G9_GAME_FLOW_GIMMICK_SUB);
    } else if (event_id == G9_GIMMICK_EVT_DEACTIVATE) {
        G9Gimmick_CloseVisual(gimmick);
        G9Gimmick_OnDeactivate(gimmick);
    } else if (event_id == G9_GIMMICK_EVT_ARM_TIMER)
        gimmick->active_timer = G9_GIMMICK_DEFAULT_TIMER;
    else if (event_id == G9_GIMMICK_EVT_TRIGGER) {
        if (G9_BOOL_NONZERO((*gimmick->trigger_byte_ptr) & G9_GIMMICK_TRIGGER_FLAG)) {
            if (!(gimmick->state_flags & G9_GIMMICK_DONE_BIT)) {
                s32 kind = gimmick->spec->gimmick_kind;
                s32 fired = 0;
                if (kind == 0)
                    fired = G9StageGimmick_Trigger(g_G9StageGimmickMgr, 4, 0);
                else if (kind == 1)
                    fired = G9StageGimmick_Trigger(g_G9StageGimmickMgr, 4, 1);
                else if (kind == 2) {
                    fired = G9StageGimmick_Trigger(g_G9StageGimmickMgr, 4, 2);
                    if (fired)
                        *gimmick->trigger_byte_ptr = 0;
                }
                if (fired) {
                    G9Sound_PlayAtScreenPos(G9_GIMMICK_SFX_BANK, G9_GIMMICK_SFX_ID, 0, 0, -1);
                    gimmick->state_flags |= G9_GIMMICK_DONE_BIT;
                }
            }
        }
    } else if (event_id == G9_GIMMICK_EVT_DESTROY) {
        void *trig_mgr;
        G9Gimmick_CloseVisual(gimmick);
        trig_mgr = G9TriggerMgr_GetInstance();
        if (trig_mgr)
            G9TriggerMgr_RemoveBox(trig_mgr, gimmick->trigger_handle);
        G9Gimmick_OnDestroy(gimmick);
    }
}
