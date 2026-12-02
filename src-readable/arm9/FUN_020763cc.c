// FUN_020763cc - readable. matched: src/arm9/FUN_020763cc.c
/* Spawn a field prop as an effect or prop actor, apply uniform fixed-point scale, and finalize it. */
#include <psz_game_v6.h>

void FieldProp_SpawnAndScale(void *prop_mgr, G6FieldPropDesc *prop_desc, G6FieldPropOut *out_slot)
{
    G6FieldPropSource *src_cfg = prop_desc->source;
    G6FieldPropActor *spawned_actor;
    G6EffectSpawnReq req;
    VecFx32 uniform_scale;

    if (src_cfg->spawn_kind == 0) {
        EffectSpawnReq_Init(&req);
        req.effect_kind = src_cfg->model_id;
        out_slot->effect_ptr = EffectMgr_SpawnSimple(&req, 0, 0);
    } else
        out_slot->handle_id = FieldPropMgr_SpawnActor(prop_mgr, src_cfg->model_id, 1, 0);
    if (src_cfg->spawn_kind == 0)
        spawned_actor = out_slot->effect_ptr;
    else
        spawned_actor = FieldPropMgr_GetActor(prop_mgr, out_slot->handle_id);
    if (spawned_actor) {
        s32 scale_val = src_cfg->scale_fx;
        vec3_set(&uniform_scale, scale_val, scale_val, scale_val);
        spawned_actor->scale = uniform_scale;
    }
    FieldProp_FinalizeSpawn(prop_mgr, prop_desc, out_slot);
}
