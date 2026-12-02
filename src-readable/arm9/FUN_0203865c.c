// FUN_0203865c - readable. matched: src/arm9/FUN_0203865c.c
/* Attach an animation from the player's 22-entry table when the actor is in a ready state. */
#include <psz_stage_ext.h>

s32 PlayerActor_PlayTableAnim(PlayerActorExt *actor, s32 anim_idx)
{
    void *res_mgr = g_StageResMgr;
    void *model_ctrl = actor->model_ctrl;
    if (model_ctrl && res_mgr) {
        PlayerAnimTable *anim_tbl = actor->anim_table;
        if (anim_tbl && anim_idx >= 0 && anim_idx < PLAYER_ANIM_TABLE_COUNT &&
            actor->anim_state - PLAYER_ANIM_STATE_READY <= PLAYER_ANIM_STATE_WINDOW) {
            StageExt_ResAttachAnimA(res_mgr, model_ctrl, anim_tbl->entries[anim_idx]);
            actor->curr_anim_idx = anim_idx;
            actor->anim_state = PLAYER_ANIM_STATE_READY;
            return 1;
        }
    }
    return 0;
}
