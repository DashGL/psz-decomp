// FUN_020c0488 - readable. matched: src/arm9/FUN_020c0488.c
/* Reset a 2D collision query work block to its initial no-hit state. */
#include <psz_engine_v3.h>

void Col2DQueryWork_Reset(Col2DQueryWork *work)
{
    work->hit_flag = 0;
    work->hit_kind = 0;
    work->max_dist = COL2D_MAX_HIT_DIST;
    Col2DHit_Reset(work->hit_info, g_ZeroCol2DHit, 0);
    work->hit_count = 0;
}
