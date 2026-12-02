// FUN_02080c54 - readable. matched: src/arm9/FUN_02080c54.c
/* Compute padded, clamped horizontal pixel bounds [min_x, max_x] of non-empty 16x48 minimap cells. */
#include <psz_gameplay_v5.h>

void MinimapGrid_CalcHorizontalBounds(u16 *tile_grid, s32 *out_bounds)
{
    s32 any_occupied = 0;
    s32 col_x, pad_px;
    u16 *cell_ptr;
    s32 row_y;

    for (col_x = 0; col_x < MINIMAP_GRID_COLS; col_x++) {
        cell_ptr = tile_grid + col_x;
        for (row_y = 0; row_y < MINIMAP_GRID_ROWS; row_y++) {
            if (*cell_ptr) {
                any_occupied = 1;
                out_bounds[0] = col_x << 3;
                break;
            }
            cell_ptr += MINIMAP_GRID_COLS;
        }
        if (any_occupied)
            break;
    }
    if (!any_occupied) {
        out_bounds[0] = 0;
        out_bounds[1] = MINIMAP_CELL_PX;
    } else {
        out_bounds[1] = MINIMAP_TOTAL_PX;
        for (col_x = MINIMAP_GRID_COLS - 1; col_x >= (out_bounds[0] >> 3); col_x--) {
            cell_ptr = tile_grid + col_x;
            for (row_y = 0; row_y < MINIMAP_GRID_ROWS; row_y++) {
                if (*cell_ptr) {
                    out_bounds[1] = (col_x << 3) + MINIMAP_CELL_PX;
                    col_x = 0;
                    break;
                }
                cell_ptr += MINIMAP_GRID_COLS;
            }
        }
    }
    out_bounds[0] -= MINIMAP_CELL_PX;
    out_bounds[1] += MINIMAP_CELL_PX;
    if (out_bounds[1] - out_bounds[0] < MINIMAP_MIN_SPAN_PX) {
        pad_px = ((52 - (out_bounds[1] - out_bounds[0])) / 8) << 2;
        out_bounds[0] -= pad_px;
        out_bounds[1] += pad_px;
    }
    if (out_bounds[0] < 0)
        out_bounds[0] = 0;
    if (out_bounds[1] > MINIMAP_TOTAL_PX)
        out_bounds[1] = MINIMAP_TOTAL_PX;
}
