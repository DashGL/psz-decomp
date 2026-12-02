// FUN_020b2a54 - readable. matched: src/arm9/FUN_020b2a54.c
/* Build an 8-entry masked room-kind weight table and pick a room kind index via a 0..9999 roll. */
#include <psz_ui_v6.h>

s32 MapGenCtrl_PickWeightedRoomKind(MapGenCtrl *ctrl, s32 mode_bit)
{
    s32 chosen_kind = -1;
    MapGenKindMasks kind_masks = g_MapGenKindMasks;
    u32 weights[MAPGEN_KIND_COUNT];
    u32 roll_val;
    s32 kind_idx;

    UiV6_MemZero(weights, MAPGEN_WEIGHT_ARRAY_BYTES);
    for (kind_idx = 0; kind_idx < MAPGEN_KIND_COUNT; kind_idx++) {
        if (kind_masks.masks[kind_idx] & (1 << mode_bit)) {
            MapGenSettings *settings = ctrl->settings;
            s32 tier_key;
            u32 weight_val;

            if (kind_idx >= 0 && kind_idx < MAPGEN_KIND_COUNT)
                tier_key = settings->kind_tiers[kind_idx];
            else
                tier_key = -1;
            if (tier_key < 0)
                weight_val = 0;
            else if (tier_key >= MAPGEN_WEIGHT_TIER_COUNT)
                weight_val = 0;
            else
                weight_val = settings->tier_weights[tier_key];
            weights[kind_idx] = weight_val;
        } else
            weights[kind_idx] = 0;
    }
    roll_val = UiV6_MapGenRandBounded(MAPGEN_WEIGHT_ROLL_MAX);
    {
        u32 weight_sum = 0;
        for (kind_idx = 0; kind_idx < MAPGEN_KIND_COUNT; kind_idx++) {
            weight_sum += weights[kind_idx];
            if (roll_val < weight_sum) {
                chosen_kind = kind_idx;
                break;
            }
        }
    }
    return chosen_kind;
}
