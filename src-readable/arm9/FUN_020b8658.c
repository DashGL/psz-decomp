// FUN_020b8658 - readable. matched: src/arm9/FUN_020b8658.c
/* Dispatch actor visual/effect parameter setup across 41 mode indices (0..40). */
#include "psz_upper_v7.h"

void EffectOut_DispatchMode(void *effect_ctx, UpperEffectOut *out_cfg, s32 mode)
{
    if (!out_cfg)
        return;
    switch (mode) {
    case 0:  case 1:  case 2:  case 3:  case 4:
    case 5:  case 6:  case 7:  case 8:  case 9:
    case 10: case 11: case 12: case 13: case 14:
    case 15: case 16: case 17: case 18:
        EffectOut_SetupGroupA(effect_ctx, out_cfg, mode);
        break;
    case 19: case 20: case 21: case 22: case 23:
    case 24: case 25: case 26: case 27: case 28:
    case 29: case 30: case 31: case 32:
        EffectOut_SetupGroupB(effect_ctx, out_cfg, mode);
        break;
    case 35: case 36: case 37:
        EffectOut_SetupGroupC(effect_ctx, out_cfg, mode);
        break;
    case 38:
        EffectOut_SetupMode38(effect_ctx, out_cfg);
        break;
    case 33:
        EffectOut_SetupMode33(effect_ctx, out_cfg);
        break;
    case 34:
        EffectOut_SetupMode34(effect_ctx, out_cfg);
        break;
    case 39:
        EffectOut_SetupMode39(effect_ctx, out_cfg);
        break;
    case 40:
        out_cfg->active = 1;
        out_cfg->flags |= 1;
        break;
    default:
        EffectOut_SetupGroupA(effect_ctx, out_cfg, mode);
        break;
    }
}
