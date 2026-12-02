// FUN_0209a80c - readable. matched: src/arm9/FUN_0209a80c.c
/* Reset a MinimapCell to invalid cell ID (-1) and zero flag/state bytes. */
#include <psz_world_fx.h>

void MinimapCell_Reset(MinimapCell *cell)
{
    cell->cell_id = MINIMAP_CELL_INVALID;
    cell->flags = 0;
    cell->state = 0;
}
