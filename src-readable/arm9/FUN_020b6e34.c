// FUN_020b6e34 - readable. matched: src/arm9/FUN_020b6e34.c
/* Map a 5x5 grid tile ID at slot_idx to its clamped column or row tier (0..3) by axis mode. */
#include "psz_upper_v7.h"

s32 GridTile_GetAxisTier(void *unused_ctx, s32 axis_mode, UpperGridTileTable *tile_tbl, s32 slot_idx)
{
    if (tile_tbl && slot_idx >= 0 && slot_idx < 8) {
        if (UPPER7_TO_U32(axis_mode - 1) <= 2) {
            switch (tile_tbl->tile_ids[slot_idx]) {
            case 0: case 5: case 10: case 15: case 20:
                return 0;
            case 1: case 6: case 11: case 16: case 21:
                return 1;
            case 2: case 7: case 12: case 17: case 22:
                return 2;
            case 3: case 8: case 13: case 18: case 23:
                return 3;
            case 4: case 9: case 14: case 19: case 24:
                return 3;
            }
        } else {
            switch (tile_tbl->tile_ids[slot_idx]) {
            case 0: case 1: case 2: case 3: case 4:
                return 0;
            case 5: case 6: case 7: case 8: case 9:
                return 1;
            case 10: case 11: case 12: case 13: case 14:
                return 2;
            case 15: case 16: case 17: case 18: case 19:
                return 3;
            case 20: case 21: case 22: case 23: case 24:
                return 3;
            }
        }
    }
    return -1;
}
