// FUN_020337d0 - readable. matched: src/arm9/FUN_020337d0.c
/* Look up a registered stage actor by ID and query its type-specific virtual metric. */
#include <psz_stage_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 StageActor_QueryTypeMetricV5(u32 actor_id, u32 *out_metric)
{
    void *actor = StageActorRegistry_FindV5(g_StageActorRegistryV5, actor_id);
    if (actor) {
        StageActorTypeACppV5 *as_type_a = (StageActorTypeACppV5 *)StageActor_AsTypeAV5(actor);
        StageActorTypeBCppV5 *as_type_b = (StageActorTypeBCppV5 *)StageActor_AsTypeBV5(actor);
        if (as_type_a) {
            *out_metric = as_type_a->QueryMetric();
            return 1;
        }
        if (as_type_b) {
            *out_metric = as_type_b->QueryMetric();
            return 1;
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
