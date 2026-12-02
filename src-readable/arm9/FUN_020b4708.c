// FUN_020b4708 - readable. matched: src/arm9/FUN_020b4708.c
/* Show or hide the world beacon indicator sprite depending on the local player's proximity to the target. */
#include <psz_ui_v6.h>

void WorldBeacon_UpdatePlayerIndicator(void)
{
    WorldPickupVisual *target = g_WorldBeaconState[0].target_visual;

    if (target) {
        if (!g_ActiveFieldPlayerUnk)
            return;
        {
            VecFx32 target_pos = target->pos;
            VecFx32 player_pos = g_ActiveFieldPlayerUnk->pos;
            s32 delta_x = target_pos.x - player_pos.x;
            s32 delta_z = target_pos.z - player_pos.z;
            s32 scaled_x;
            s32 scaled_z;
            u32 dist_sq;

            if (delta_x < 0)
                delta_x *= -1;
            if (delta_z < 0)
                delta_z *= -1;
            scaled_x = delta_x >> 8;
            scaled_z = delta_z >> 8;
            dist_sq = scaled_x * scaled_x + scaled_z * scaled_z;
            if (delta_x < BEACON_IND_AXIS_MAX && delta_z < BEACON_IND_AXIS_MAX &&
                dist_sq < BEACON_IND_DIST_SQ_MAX) {
                if (g_WorldBeaconState[0].indicator_handle &&
                    !UiV6_IndicatorIsVisible(g_WorldBeaconState[0].indicator_handle) &&
                    UiV6_PickupPromptMgrGet()->active_slot == BEACON_IND_PROMPT_IDLE) {
                    UiV6_IndicatorSetVisible(g_WorldBeaconState[0].indicator_handle, 1);
                    UiV6_IndicatorResetAnim(g_WorldBeaconState[0].indicator_handle);
                }
            } else if (g_WorldBeaconState[0].indicator_handle)
                UiV6_IndicatorSetVisible(g_WorldBeaconState[0].indicator_handle, 0);
        }
    } else if (g_WorldBeaconState[0].indicator_handle)
        UiV6_IndicatorSetVisible(g_WorldBeaconState[0].indicator_handle, 0);
}
