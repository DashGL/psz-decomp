// FUN_020b44f8 - readable. matched: src/arm9/FUN_020b44f8.c
/* Test whether the active field player is within pickup proximity and notify the pickup prompt manager. */
#include <psz_ui_v6.h>

void WorldPickupObj_CheckProximity(WorldPickupObj *pickup)
{
    FieldPlayerHpView *player = g_ActiveFieldPlayerUnk;

    if (!pickup->collected) {
        WorldPickupVisual *visual = pickup->visual;
        if (visual && player) {
            VecFx32 pickup_pos = visual->pos;
            VecFx32 player_pos = player->pos;
            s32 delta_x = pickup_pos.x - player_pos.x;
            s32 delta_z = pickup_pos.z - player_pos.z;
            u32 dist_sq;

            if (delta_x < 0)
                delta_x *= -1;
            if (delta_z < 0)
                delta_z *= -1;
            dist_sq = (delta_x >> 8) * (delta_x >> 8) + (delta_z >> 8) * (delta_z >> 8);
            if (delta_x < PICKUP_PROX_AXIS_MAX && delta_z < PICKUP_PROX_AXIS_MAX &&
                dist_sq < PICKUP_PROX_DIST_SQ_MAX)
                UiV6_PickupPromptNotify(UiV6_PickupPromptMgrGet(), pickup->category, dist_sq);
        }
    }
}
