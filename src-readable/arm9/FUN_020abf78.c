// FUN_020abf78 - readable. matched: src/arm9/FUN_020abf78.c
/* Update an enemy's spatial collision circle, apply walkable pushback, and broadcast periodic position sync. */
#include <psz_ui_v6.h>

void FieldEnemy_ApplyColPushback(FieldEnemyColObj *enemy)
{
    UiVec2Fx push_delta;
    VecFx32 test_pos;

    if (UiV6_PlayerIsPushSkipped(enemy))
        return;
    enemy->circle_center.x = enemy->col_x;
    enemy->circle_center.y = enemy->col_z;
    UiV6_CircleShapeInit(enemy->col_shape, &enemy->circle_center, enemy->circle_rad);
    UiV6_SpatialSetCircleShape(UiV6_SpatialMgrGet(), enemy->col_handle, 0, enemy->col_shape);
    if (UIV6_TO_U32(enemy->action_state) < FIELD_PLAYER_PUSH_STATE_LIMIT ? UIV6_SEL_TRUE : UIV6_SEL_FALSE) {
        if (UiV6_SpatialQueryPushback(UiV6_SpatialMgrGet(), enemy->col_handle, &push_delta)) {
            vec3_set(&test_pos, enemy->pos.x + push_delta.x, enemy->pos.y, enemy->pos.z + push_delta.y);
            if (UiV6_StageTestWalkablePos(&test_pos, FIELD_PLAYER_STEP_CHECK_RAD)) {
                enemy->pos.x += push_delta.x;
                enemy->pos.z += push_delta.y;
                ++enemy->push_sync_ticks;
                if (enemy->push_sync_ticks > FIELD_ENEMY_SYNC_INTERVAL) {
                    UiV6_EnemySendPosSync(enemy->sync_sub, enemy->actor_id, &test_pos, enemy->yaw);
                    enemy->push_sync_ticks = 0;
                }
            }
        }
    }
}
