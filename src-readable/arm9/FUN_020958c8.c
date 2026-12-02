// FUN_020958c8 - readable. matched: src/arm9/FUN_020958c8.c
/* Measure frame-to-frame player displacement and update short (30-frame) and long (120-frame) idle flags. */
#include <psz_ui_v6.h>

void FieldPlayer_UpdateIdleTimers(FieldPlayerActor *player)
{
    VecFx32 move_delta;
    s32 did_move = 1;
    s32 is_still;

    vec3_copy(&move_delta, &player->pos);
    move_delta.x -= player->prev_pos.x;
    move_delta.y -= player->prev_pos.y;
    move_delta.z -= player->prev_pos.z;
    is_still = !(UIV6_VEC3_DIST_SQ_FX(move_delta) >= g_FieldPlayerIdleMoveThreshSq);
    if (UIV6_IS_NONZERO(is_still)) {
        player->idle_frames += 1;
        did_move = 0;
        if (player->idle_frames > FIELD_PLAYER_IDLE_THRESH_SHORT)
            player->idle_flags |= FIELD_PLAYER_IDLE_FLAG_SHORT;
        if (player->idle_frames > FIELD_PLAYER_IDLE_THRESH_LONG)
            player->idle_flags |= FIELD_PLAYER_IDLE_FLAG_LONG;
    }
    if (UIV6_IS_NONZERO(did_move)) {
        player->idle_frames = 0;
        player->idle_flags &= ~FIELD_PLAYER_IDLE_FLAG_SHORT;
        player->idle_flags &= ~FIELD_PLAYER_IDLE_FLAG_LONG;
    }
}
