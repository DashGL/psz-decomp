// FUN_020ab554 - readable. matched: src/arm9/FUN_020ab554.c
/* Compute ascending rank indices for two three-element score groups in table. */
#include <psz_shop_ui.h>

void ActorScore_SortRankGroups(ActorRankTable *table)
{
    int grp_idx;
    int elem_idx;
    int vals[ACTOR_RANK_ITEM_COUNT];

    for (grp_idx = 0; grp_idx < ACTOR_RANK_GROUP_COUNT; grp_idx++) {
        for (elem_idx = 0; elem_idx < ACTOR_RANK_ITEM_COUNT; elem_idx++) {
            vals[elem_idx] = table->scores[grp_idx][elem_idx];
            table->rank[grp_idx][elem_idx] = elem_idx;
        }
        for (elem_idx = 1; elem_idx < ACTOR_RANK_ITEM_COUNT; elem_idx++) {
            if (vals[elem_idx - 1] > vals[elem_idx]) {
                table->rank[grp_idx][elem_idx - 1] = elem_idx;
                table->rank[grp_idx][elem_idx] = elem_idx - 1;
            }
        }
        if (vals[0] > vals[1]) {
            int saved_idx = table->rank[grp_idx][0];
            table->rank[grp_idx][0] = table->rank[grp_idx][1];
            table->rank[grp_idx][1] = saved_idx;
        }
    }
}
