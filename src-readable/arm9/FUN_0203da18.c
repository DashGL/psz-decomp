// FUN_0203da18 - readable. matched: src/arm9/FUN_0203da18.c
/* Enter a player special action, bind hit callbacks for valid PA part slots, and notify the active camera. */
#include <psz_stage_v4.h>

void PlayerActor_EnterSpecialAction(PlayerActorV4 *actor, u32 action_a, u32 action_b)
{
    if (!PlayerActor_IsInAnimLoadV4(actor)) {
        PlayerPAAnimEntryV4 *pa_entry;
        StageResMgrV4 *res_mgr;
        PlayerAction_EnterSpecialV4(actor, action_a, action_b);
        pa_entry = PlayerBase_GetPAAnimEntryV4(actor, actor->pa_anim_id);
        actor->hit_cb_cleared = 0;
        if (pa_entry) {
            u32 slot_idx;
            for (slot_idx = 0; slot_idx < PLAYER_PA_PART_SLOTS; slot_idx++)
                if (pa_entry->part_ids[slot_idx] != STAGE_V4_U8_NONE)
                    PlayerActor_SetHitCallbackV4(actor, slot_idx, g_PlayerHitCbThumbV4);
        }
        res_mgr = STAGE_V4_GET_RES_MGR();
        if (res_mgr) {
            StageCameraNodeV4 *cam = res_mgr->cameras[res_mgr->active_cam_idx];
            if (cam)
                cam->vtable[13](cam);
        }
    }
}
