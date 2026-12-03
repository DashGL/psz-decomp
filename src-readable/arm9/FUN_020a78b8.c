// FUN_020a78b8 - readable. matched: src/arm9/FUN_020a78b8.c
/* Evolve a Mag at level 60+ from a tier-3 base stage (0, 3, 6, 9) according to its dominant stat. */
#include "psz_game_v10.h"

int Mag_TryEvolveStage3(G10MagRecord *mag)
{
    int evolved = 0;
    int next_stage;
    int total_level = G10_MagGetTotalLevel(mag);
    int cur_stage = (mag->stage_word & 0xf00) >> 8;
    int stat_pow = (mag->stats_word & 0x01fc0000) >> 18;
    int stat_grd = (mag->stats_word & 0x0003f800) >> 11;
    int stat_hit = (mag->stats_word & 0x000007f0) >> 4;
    int stat_mnd = (mag->stage_word & 0x7f000000) >> 24;

    next_stage = cur_stage;
    if (total_level >= G10_MAG_EVOLVE_MIN_LEVEL && cur_stage % 3 == 0) {
        switch (cur_stage) {
        case 0:
            if ((stat_pow > stat_grd && stat_pow > stat_hit && stat_pow > stat_mnd) || (stat_hit > stat_pow && stat_hit > stat_grd && stat_hit > stat_mnd))
                next_stage = 1;
            else if ((stat_grd > stat_pow && stat_grd > stat_hit && stat_grd > stat_mnd) || (stat_mnd > stat_pow && stat_mnd > stat_grd && stat_mnd > stat_hit))
                next_stage = 2;
            break;
        case 3:
            if ((stat_pow > stat_grd && stat_pow > stat_hit && stat_pow > stat_mnd) || (stat_grd > stat_pow && stat_grd > stat_hit && stat_grd > stat_mnd))
                next_stage = 4;
            else if ((stat_hit > stat_pow && stat_hit > stat_grd && stat_hit > stat_mnd) || (stat_mnd > stat_pow && stat_mnd > stat_grd && stat_mnd > stat_hit))
                next_stage = 5;
            break;
        case 6:
            if ((stat_pow > stat_grd && stat_pow > stat_hit && stat_pow > stat_mnd) || (stat_mnd > stat_pow && stat_mnd > stat_grd && stat_mnd > stat_hit))
                next_stage = 7;
            else if ((stat_hit > stat_pow && stat_hit > stat_grd && stat_hit > stat_mnd) || (stat_grd > stat_pow && stat_grd > stat_hit && stat_grd > stat_mnd))
                next_stage = 8;
            break;
        case 9:
            if ((stat_hit > stat_pow && stat_hit > stat_grd && stat_hit > stat_mnd) || (stat_grd > stat_pow && stat_grd > stat_hit && stat_grd > stat_mnd))
                next_stage = 10;
            else if ((stat_pow > stat_grd && stat_pow > stat_hit && stat_pow > stat_mnd) || (stat_mnd > stat_pow && stat_mnd > stat_grd && stat_mnd > stat_hit))
                next_stage = 11;
            break;
        case 1:
        case 2:
        case 4:
        case 5:
        case 7:
        case 8:
        default:
            break;
        }
    }
    if (cur_stage != next_stage) {
        G10_MAG_STAGE_U32(mag) = (G10_MAG_STAGE_U32(mag) & ~G10_MAG_STAGE_MASK) | (G10_AS_U32(next_stage) << 8);
        G10_MAG_STAGE_U32(mag) &= ~G10_MAG_SUB_MASK;
        evolved = 1;
    }
    return evolved;
}
