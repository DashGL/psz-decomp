// FUN_0209f60c - readable. matched: src/arm9/FUN_0209f60c.c
/* Construct an interactive stage switch object, wire its predicates, and spawn its idle FX if untriggered. */
#include <psz_ui_v7.h>

StageSwitchFxObj *StageSwitchFxObj_Ctor(StageSwitchFxObj *sw, void *spawn_desc)
{
    StageFxSpawnDesc fx_desc;
    s32 is_done;

    FieldObj_InitBase(sw, spawn_desc, STAGE_SWITCH_OBJ_KIND);
    FieldInteract_Init(&sw->interact_vtable, FieldObj_GetObjectId(sw), STAGE_SWITCH_INTERACT_KIND);
    sw->vtable = g_StageSwitchMainVtable;
    sw->interact_vtable = g_StageSwitchInteractVtable;
    sw->config = *sw->cfg_ref;
    sw->state_flags = FieldObj_GetStateFlags(sw);
    FieldPred_Init(sw->pred_a, sw->config->pred_a_data, 1, 1);
    FieldPred_Init(sw->pred_b, sw->config->pred_b_data, 1, 0);
    FieldPred_Init(sw->pred_c, sw->config->pred_c_data, 1, 1);
    sw->idle_fx = 0;
    sw->active_state = 0;
    sw->extra_state = 0;
    is_done = 0;
    if (*sw->state_flags & 1)
        is_done = 1;
    if (!is_done) {
        SpawnFxDesc_Init(UIV7_AS_PTR(NpcSpawnEffectDesc, &fx_desc));
        fx_desc.position = sw->position;
        fx_desc.yaw = sw->yaw;
        fx_desc.fx_kind = STAGE_SWITCH_FX_KIND;
        fx_desc.owner_id = FieldObj_GetObjectId(sw);
        sw->idle_fx = SpawnFx_Create(UIV7_AS_PTR(NpcSpawnEffectDesc, &fx_desc), 0, 0);
        if (sw->idle_fx) {
            sw->idle_fx->flags |= 2;
            sw->idle_fx->flags |= 1;
        }
    }
    sw->trigger_offset = 0;
    sw->trigger_radius = STAGE_SWITCH_RADIUS;
    return sw;
}
