// FUN_02030b6c - readable. matched: src/arm9/FUN_02030b6c.c
/* Populate a spawn output list from stage records, optionally selecting a weighted random subset. */
#define FB_USE_ALWAYS_INLINE
#include "psz_arm9_final_b.h"

#ifdef __cplusplus
extern "C" {
#endif

void SpawnList_CreateObjects(FbSpawnOutput *output, FbSpawnRecordList *records, u32 *spawn_counter, int use_random_subset)
{
    u32 max_count = records->count;
    u8 shuffle[20];
    FbRngState rng;
    FbSpawnWeights weights;

    if (max_count > 20)
        max_count = 20;
    FbSpawnSelection selection;
    selection.count = 0;
    selection.active = 0;
    for (int slot = 0; slot < 3; slot++)
        selection.selected[slot] = 0;
    output->count = max_count;

    if (use_random_subset) {
        FbStageCfgHead *stage_cfg = g_FbStageCfgPtr;
        FbStageZoneCfg *zone_cfg = FbStageCfg_LookupZone(stage_cfg, stage_cfg->zone_index);
        if (zone_cfg) {
            u32 seed = zone_cfg->seed;
            u32 chosen_count;

            weights = g_FbSpawnWeights;
            if (!max_count) {
                chosen_count = 0;
                selection.active = 0;
            } else {
                int weight_idx;
                u32 accum, roll;

                if (max_count > 20)
                    max_count = 20;
                selection.active = 1;
                FbRng_Init(&rng, FB_U64(seed));
                selection.count = 0;
                roll = FbRng_NextRange(&rng, 100);
                accum = 0;
                for (weight_idx = 0; weight_idx < 4; weight_idx++) {
                    accum += weights.weights[weight_idx];
                    if (accum > roll) {
                        selection.count = weight_idx;
                        break;
                    }
                }
                chosen_count = selection.count;
                if (chosen_count) {
                    for (u32 idx = 0; idx < max_count; idx++)
                        shuffle[idx] = idx;
                    for (u32 idx = 0; idx < max_count; idx++) {
                        u32 swap_idx = FbRng_NextRange(&rng, max_count);
                        u8 saved = shuffle[swap_idx];
                        shuffle[swap_idx] = shuffle[idx];
                        shuffle[idx] = saved;
                    }
                    for (u32 idx = 0; idx < selection.count; idx++)
                        selection.selected[idx] = shuffle[idx];
                    chosen_count = selection.count;
                }
                FbRng_Destroy(&rng);
            }
            output->count = chosen_count;
        }
    }

    if (!output->count)
        return;
    output->items = FB_ALLOC_SPAWN_ITEMS(output->count);
    if (!output->items)
        return;
    for (u32 idx = 0; idx < output->count; idx++)
        output->items[idx] = 0;

    u32 total_records = records->count;
    FbSpawnEntry *entry = records->entries;
    register u32 created_count = 0;
    for (u32 rec_idx = 0; rec_idx < total_records; rec_idx++, entry++) {
        int allowed;

        if (selection.active)
            allowed = selection.Contains(rec_idx);
        else
            allowed = 1;
        if (!allowed)
            continue;

        FbSpawnFactoryFn *factory = FbSpawnFactory_Lookup(entry->factory_id);
        if (!factory || !*factory)
            continue;
        if (created_count >= output->count)
            continue;

        int within_cap = 1;
        if (spawn_counter) {
            entry->counter_slot = *spawn_counter;
            if (++(*spawn_counter) > 20)
                within_cap = 0;
        }
        if (!within_cap)
            continue;

        FbSpawnObj *spawned = (*factory)(entry);
        if (spawned) {
            spawned->OnSpawn();
            output->items[created_count] = spawned;
            created_count++;
        }
    }
}

#ifdef __cplusplus
}
#endif
