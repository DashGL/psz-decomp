// FUN_020386b4 - readable. matched: src/arm9/FUN_020386b4.c
/* Attach a movement animation from the 22-entry table to the player's model during valid states. */
#include <psz_stage_v4.h>

s32 PlayerActor_PlayTableAnim(PlayerActorV4 *actor, s32 anim_idx)
{
    void *res_mgr = g_ResMgrV4;
    void *model = actor->model_obj;
    if (model && res_mgr) {
        PlayerAnimIdTableV4 *tbl = actor->anim_table;
        if (tbl && anim_idx >= 0 && anim_idx < PLAYER_ANIM_TABLE_COUNT
            && actor->action_state - PLAYER_STATE_MOVE_MIN <= PLAYER_STATE_MOVE_SPAN) {
            ResMgr_AttachAnimTypeBV4(res_mgr, model, tbl->anim_ids[anim_idx]);
            return 1;
        }
    }
    return 0;
}
