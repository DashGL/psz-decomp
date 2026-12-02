// FUN_020abd74 - readable. matched: src/arm9/FUN_020abd74.c
/* Sync an enemy collider's bounds and update its spatial collision flags as its disable timer ticks down. */
#include <psz_ui_v6.h>

void FieldEnemy_UpdateColTimer(FieldEnemyColObj *enemy)
{
    UiV6_EnemyColSyncBounds(enemy->col_collider, enemy->col_shape);
    if (enemy->col_disable_timer > 0 || UiV6_PlayerIsColDisabled(enemy)) {
        enemy->col_disable_timer--;
        if (UIV6_ENUM_BIT(enemy->action_flags, FIELD_PLAYER_FLAG_COL_EXPIRED)) {
            enemy->col_flags |= FIELD_PLAYER_COL_FLAG_ENABLED;
            UiV6_SpatialSetEntryFlags(UiV6_SpatialMgrGet(), enemy->col_handle, 0, enemy->col_entry);
        } else {
            enemy->col_flags &= ~FIELD_PLAYER_COL_FLAG_ENABLED;
            UiV6_SpatialSetEntryFlags(UiV6_SpatialMgrGet(), enemy->col_handle, 0, enemy->col_entry);
        }
        if (enemy->col_disable_timer == 0) {
            enemy->action_flags &= ~FIELD_PLAYER_FLAG_COL_LOCKED;
            enemy->action_flags &= ~FIELD_PLAYER_FLAG_COL_EXPIRED;
        }
    } else {
        enemy->action_flags &= ~FIELD_PLAYER_FLAG_COL_LOCKED;
        enemy->col_flags |= FIELD_PLAYER_COL_FLAG_ENABLED;
        UiV6_SpatialSetEntryFlags(UiV6_SpatialMgrGet(), enemy->col_handle, 0, enemy->col_entry);
    }
}
