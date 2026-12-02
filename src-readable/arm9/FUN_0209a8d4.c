// FUN_0209a8d4 - readable. matched: src/arm9/FUN_0209a8d4.c
/* Forward minimap grid teardown to MinimapGrid_Destroy. */
#include <psz_world_fx.h>

void MinimapGrid_Cleanup(void *grid)
{
    MinimapGrid_Destroy(grid);
}
