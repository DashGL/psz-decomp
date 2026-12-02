// FUN_02050d64 - readable. matched: src/arm9/FUN_02050d64.c
/* Append an actor's model resource ID and bounds triple to the active combat resource list. */
#include <psz_gameplay_v5.h>

s32 CombatResList_AppendFromActor(void *actor)
{
    if (actor) {
        void *model_res = Actor_GetModelRes(actor);
        if (model_res) {
            u32 res_id = ModelRes_GetId(model_res);
            u32 bound_a;
            u32 bound_b;
            CombatResList *res_list;

            ModelRes_GetBounds(model_res, &bound_a, &bound_b);
            res_list = CombatResList_GetActive();
            if (res_list) {
                u32 saved_b = bound_b;
                u32 saved_a = bound_a;
                u32 write_idx = res_list->count;
                CombatResTriple *entry;

                res_list->count = write_idx + 1;
                entry = &res_list->entries[write_idx];
                entry->res_id = res_id;
                entry->param_a = saved_a;
                entry->param_b = saved_b;
                return 1;
            }
        }
    }
    return 0;
}
