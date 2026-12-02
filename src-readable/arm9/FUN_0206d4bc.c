// FUN_0206d4bc - readable. matched: src/arm9/FUN_0206d4bc.c
/* Reset an area configuration and apply the preset parameter tuple for the requested kind (0..7). */
#include <psz_gameplay_v5.h>

void AreaConfig_ApplyPreset(void *cfg, u32 preset_kind, s32 tier_val, s32 mode_val)
{
    s32 tier_valid;
    s32 mode_allowed;

    AreaConfig_Reset(cfg);
    if (tier_val >= AREA_CFG_VAL_MIN && tier_val < AREA_CFG_VAL_MAX_EXCL)
        tier_valid = 1;
    else
        tier_valid = 0;
    if (mode_val == 0 || mode_val == 2)
        mode_allowed = 1;
    else
        mode_allowed = 0;

    switch (preset_kind) {
    case 0:
        if (tier_valid && mode_allowed)
            AreaConfig_SetParams(cfg, tier_val, mode_val, 4, 4, 1);
        break;
    case 1:
        if (tier_valid && mode_allowed)
            AreaConfig_SetParams(cfg, tier_val, mode_val, 4, 4, 3);
        break;
    case 2:
        if (tier_valid && mode_allowed)
            AreaConfig_SetParams(cfg, tier_val, mode_val, 4, 4, 4);
        break;
    case 3:
        if (tier_valid && mode_allowed)
            AreaConfig_SetParams(cfg, tier_val, mode_val, 4, 4, 5);
        break;
    case 4:
        if (tier_valid && mode_allowed)
            AreaConfig_SetParams(cfg, tier_val, mode_val, 4, 4, 6);
        break;
    case 5:
        if (tier_valid)
            AreaConfig_SetParams(cfg, tier_val, 1, 4, 4, 2);
        break;
    case 6:
        if (tier_valid && mode_allowed)
            AreaConfig_SetParams(cfg, tier_val, mode_val, 4, 0, 1);
        break;
    case 7:
        if (tier_valid && mode_allowed)
            AreaConfig_SetParams(cfg, tier_val, mode_val, 4, 2, 2);
        break;
    }
}
