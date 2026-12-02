// FUN_02083484 - readable. matched: src/arm9/FUN_02083484.c
/* Fetch the cardinal 2D grid step (dx, dy) for dir_idx in [0, 4). */
#include <psz_save.h>

extern const GridDirDeltaTable g_GridDirDeltas;

s32 RoomGrid_GetDirDelta(s32 *out_dx, s32 *out_dy, s32 dir_idx)
{
    GridDirDeltaTable deltas = g_GridDirDeltas;

    if (dir_idx >= 0 && dir_idx < AREA_ROOM_EXIT_COUNT) {
        *out_dx = deltas.dirs[dir_idx].dx;
        *out_dy = deltas.dirs[dir_idx].dy;
        return 1;
    }
    return 0;
}
