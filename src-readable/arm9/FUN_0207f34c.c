// FUN_0207f34c - readable. matched: src/arm9/FUN_0207f34c.c
/* Update a stage tile cell's flag bit on one subcell or all four subcells via member-pointer call. */
#include <psz_gameplay_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void StageTileGrid_SetCellFlag(StageTileGrid *grid, s32 section_idx, s32 cell_idx, s32 subcell_idx, s32 enable, s32 apply_all)
{
    if (cell_idx != -1 && section_idx >= 0 && grid->section_count > section_idx &&
        cell_idx >= 0 && cell_idx < TILE_GRID_MAX_CELLS &&
        subcell_idx >= 0 && subcell_idx < TILE_GRID_SUBCELLS) {
        s32 flat_base = (cell_idx + (section_idx << 7)) << 2;
        const StageTileFlagFn flag_fn = enable ? g_StageTileFlagTable[0] : g_StageTileFlagTable[1];

        if (grid->cells) {
            if (apply_all) {
                for (s32 sub_step = 0; sub_step < TILE_GRID_SUBCELLS; sub_step++)
                    (grid->cells->*flag_fn)(flat_base + sub_step);
            } else {
                (grid->cells->*flag_fn)(flat_base + subcell_idx);
            }
        }
    }
}

#ifdef __cplusplus
}
#endif
