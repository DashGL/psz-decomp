// FUN_020bf1e0 - readable. matched: src/arm9/FUN_020bf1e0.c
/* First-fit allocate a contiguous run of shape_count 52-byte ColShape slots from the 96-slot pool. */
#include <psz_engine_ext.h>

ColShape *ColPool_AllocShapes(ColPool *pool, s32 shape_count)
{
    ColShape *base_shapes = pool->shapes;
    s32 run_start = 0;

    for (;;) {
        s32 scan_pos;
        s32 avail;

        while (run_start < COL_POOL_SHAPE_CAP && pool->shape_runs[run_start])
            run_start += pool->shape_runs[run_start];
        if (run_start >= COL_POOL_SHAPE_CAP)
            break;
        scan_pos = run_start;
        avail = 0;
        while (scan_pos < COL_POOL_SHAPE_CAP && pool->shape_runs[scan_pos] == 0
               && avail < shape_count) {
            scan_pos++;
            avail++;
        }
        if (scan_pos < COL_POOL_SHAPE_CAP && avail == shape_count) {
            pool->shape_runs[run_start] = shape_count;
            return &base_shapes[run_start];
        }
        run_start = scan_pos;
    }
    return 0;
}
