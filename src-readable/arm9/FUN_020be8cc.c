// FUN_020be8cc - readable. matched: src/arm9/FUN_020be8cc.c
/* Test all active 2D collision shapes between two nodes and dispatch one-way or two-way overlap callbacks. */
#include "psz_arm9_final_d.h"

extern "C" void FdColl2D_TestNodePair(void *world, FdCollNode2D *node_a, FdCollNode2D *node_b)
{
    FdCollHit2D hit_a, hit_b;
    FdVec2Fx pt_a, pt_b;
    FdCollNodeData2D *data_a = node_a->data;
    FdCollMask2D *mask_a = &data_a->mask;
    FdCollMask2D *mask_b = &node_b->data->mask;
    int sensor_only = FD_SELECT_BOOL(!(mask_a->category & mask_b->sensor_mask) || !(mask_b->category & mask_a->sensor_mask));
    FdCollShape2D *end_a = data_a->shapes + data_a->count;

    hit_a.point = &pt_a;
    hit_a.node = node_a;
    hit_a.shape = data_a->shapes;
    hit_a.index = 0;

    FdCollNodeData2D *data_b = node_b->data;
    FdCollShape2D *start_b = data_b->shapes;
    FdCollShape2D *end_b = start_b + data_b->count;
    hit_b.node = node_b;
    hit_b.point = &pt_b;

    while (hit_a.shape < end_a) {
        u32 flags_a = hit_a.shape->flags;
        if (!FD_SELECT_BOOL(flags_a & 1)) {
            int sensor_a = FD_SELECT_BOOL(sensor_only || (flags_a & 2));
            hit_b.index = 0;
            for (hit_b.shape = start_b; hit_b.shape < end_b; hit_b.shape++, hit_b.index++) {
                u32 flags_b = hit_b.shape->flags;
                if (!FD_SELECT_BOOL(flags_b & 1)) {
                    int sensor_b = FD_SELECT_BOOL(flags_b & 2);
                    if (sensor_a || sensor_b) {
                        if (!FdColl2D_TestShapePair(hit_a.shape, 0, hit_b.shape, 0))
                            continue;
                        pt_a.x = FdColl2D_ZeroPointDat.x;
                        pt_a.y = FdColl2D_ZeroPointDat.y;
                        pt_b.x = FdColl2D_ZeroPointDat.x;
                        pt_b.y = FdColl2D_ZeroPointDat.y;
                    } else if (!FdColl2D_TestShapePair(hit_a.shape, &pt_a, hit_b.shape, &pt_b)) {
                        continue;
                    }
                    if (!(mask_a->category & mask_b->push_mask))
                        FdColl2D_DispatchOneWay(world, &hit_a, &hit_b);
                    else if (!(mask_b->category & mask_a->push_mask))
                        FdColl2D_DispatchOneWay(world, &hit_b, &hit_a);
                    else
                        FdColl2D_DispatchTwoWay(world, &hit_a, &hit_b);
                }
            }
        }
        hit_a.shape++;
        hit_a.index++;
    }
}
