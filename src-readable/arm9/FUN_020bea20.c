// FUN_020bea20 - readable. matched: src/arm9/FUN_020bea20.c
/* Sweep all active collision shape pairs between two collision nodes and record each overlapping hit. */
#include "psz_game_v10.h"

void Collision_TestNodePair(void *col_mgr, G10ColNode *node_a, G10ColNode *node_b)
{
    G10ColData *data_a = node_a->data;
    G10ColMask *mask_a = &data_a->mask;
    G10ColMask *mask_b = &node_b->data->mask;
    int passive_pair;
    G10ColShape *end_a, *start_b, *end_b;
    G10ColHit hit_a, hit_b;
    G10ColPoint pt_a, pt_b;
    int zero_x, zero_y;

    if (!(mask_a->target_bits & mask_b->group_bits))
        return;
    passive_pair = !((mask_a->group_bits & mask_b->active_bits) && (mask_a->active_bits & mask_b->group_bits));
    end_a = data_a->shapes + data_a->shape_count;
    hit_a.node = node_a;
    hit_a.point = &pt_a;
    hit_a.shape = data_a->shapes;
    hit_a.shape_index = 0;
    start_b = node_b->data->shapes;
    end_b = start_b + node_b->data->shape_count;
    hit_b.node = node_b;
    hit_b.point = &pt_b;
    zero_x = G10_ColZeroPoint.x;
    zero_y = G10_ColZeroPoint.y;

    while (hit_a.shape < end_a) {
        if (G10_FLAG_CLEAR(hit_a.shape->flags, G10_COL_SHAPE_DISABLED)) {
            int is_passive = G10_SELECT_BOOL(passive_pair || (hit_a.shape->flags & G10_COL_SHAPE_PASSIVE));
            hit_b.shape_index = 0;
            for (hit_b.shape = start_b; hit_b.shape < end_b; hit_b.shape++, hit_b.shape_index++) {
                if (G10_FLAG_CLEAR(hit_b.shape->flags, G10_COL_SHAPE_DISABLED)) {
                    int b_passive = !!(hit_b.shape->flags & G10_COL_SHAPE_PASSIVE);
                    if (is_passive || G10_NOT_ZERO(b_passive)) {
                        if (!G10_ColTestShapePair(hit_a.shape, 0, hit_b.shape, 0))
                            continue;
                        pt_a.y = zero_y;
                        pt_a.x = zero_x;
                        pt_b.x = zero_x;
                        pt_b.y = zero_y;
                    } else if (!G10_ColTestShapePair(hit_a.shape, &pt_a, hit_b.shape, &pt_b))
                        continue;
                    G10_ColRecordHit(col_mgr, &hit_a, &hit_b);
                }
            }
        }
        hit_a.shape++;
        hit_a.shape_index++;
    }
}
