// FUN_02095bd4 - readable. matched: src/arm9/FUN_02095bd4.c
/* Execute the field player's per-frame update pipeline (idle check, hitbox transform, collision, regen, prev pos). */
#include <psz_ui_v6.h>

void FieldPlayer_TickFrame(FieldPlayerActor *player)
{
    s32 cur_state;
    VecFx32 saved_pos;

    if (!UIV6_ENUM_BIT(player->action_flags, FIELD_PLAYER_FLAG_ACTIVE_TICK))
        return;
    cur_state = player->action_state;
    if (cur_state == FIELD_PLAYER_STATE_RUN) {
        UiV6_PlayerUpdateRunAnim(player);
        FieldPlayer_UpdateIdleTimers(player);
    } else if (UIV6_TO_U32(cur_state - FIELD_PLAYER_STATE_ATK_BASE) <= 1u)
        FieldPlayer_UpdateIdleTimers(player);
    else {
        player->idle_flags &= ~FIELD_PLAYER_IDLE_FLAG_SHORT;
        player->idle_flags &= ~FIELD_PLAYER_IDLE_FLAG_LONG;
        player->idle_frames = 0;
    }
    if (player->hitbox_ctrl)
        UiV6_HitboxUpdateTransform(player->hitbox_ctrl, &player->pos, player->yaw);
    FieldPlayer_UpdateCollisionBounds(player);
    UiV6_FieldPlayerUpdateAction(player);
    UiV6_PlayerUpdateTimers(player);
    FieldPlayer_TickPassiveRegen(player);
    UiV6_PlayerPostFrameTick(player);
    vec3_copy(&saved_pos, &player->pos);
    player->prev_pos = saved_pos;
}
