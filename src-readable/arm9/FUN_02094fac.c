// FUN_02094fac - readable. matched: src/arm9/FUN_02094fac.c
/* Update a field player's collision eligibility flags, circle collider, and walkable pushback displacement. */
#include <psz_ui_v6.h>

void FieldPlayer_UpdateCollisionBounds(FieldPlayerActor *player)
{
    UiVec2Fx circle_center;
    UiVec2Fx push_delta;
    VecFx32 test_pos;

    if (UiV6_PlayerIsColDisabled(player) || player->col_disable_timer > 0) {
        player->col_flags &= ~FIELD_PLAYER_COL_FLAG_ENABLED;
        UiV6_SpatialSetEntryFlags(UiV6_SpatialMgrGet(), player->col_handle, 0, player->col_entry);
        if (player->col_disable_timer > 0) {
            player->col_disable_timer--;
            if (player->col_disable_timer <= 0) {
                player->action_flags &= ~FIELD_PLAYER_FLAG_COL_LOCKED;
                player->action_flags &= ~FIELD_PLAYER_FLAG_COL_EXPIRED;
            }
        }
    } else {
        player->action_flags &= ~FIELD_PLAYER_FLAG_COL_LOCKED;
        player->col_flags |= FIELD_PLAYER_COL_FLAG_ENABLED;
        UiV6_SpatialSetEntryFlags(UiV6_SpatialMgrGet(), player->col_handle, 0, player->col_entry);
    }
    if (!UiV6_PlayerIsPushSkipped(player)) {
        circle_center.x = player->col_x;
        circle_center.y = player->col_z;
        UiV6_CircleShapeInit(player->col_shape, &circle_center, FIELD_PLAYER_COL_RADIUS);
        UiV6_SpatialSetCircleShape(UiV6_SpatialMgrGet(), player->col_handle, 0, player->col_shape);
        if ((UIV6_TO_U32(player->action_state) < FIELD_PLAYER_PUSH_STATE_LIMIT ? UIV6_SEL_TRUE : UIV6_SEL_FALSE) &&
            UiV6_SpatialQueryPushback(UiV6_SpatialMgrGet(), player->col_handle, &push_delta)) {
            vec3_set(&test_pos, player->pos.x + push_delta.x, player->pos.y, player->pos.z + push_delta.y);
            if (UiV6_StageTestWalkablePos(&test_pos, FIELD_PLAYER_STEP_CHECK_RAD)) {
                player->pos.x += push_delta.x;
                player->pos.z += push_delta.y;
                player->col_x = player->pos.x;
                player->col_z = player->pos.z;
            }
        }
    }
}
