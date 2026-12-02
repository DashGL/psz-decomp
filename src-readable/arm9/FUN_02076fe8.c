// FUN_02076fe8 - readable. matched: src/arm9/FUN_02076fe8.c
/* Construct a type-6 field switch object and allocate an optional linked-trigger condition. */
#include <psz_game_v6.h>

G6FieldSwitchObj *FieldSwitch_Ctor(G6FieldSwitchObj *sw_obj, void *source_desc)
{
    s32 slot_idx;
    void *cond_mem;

    FieldObj_BaseCtor(sw_obj, source_desc, 6);
    FieldSwitchSub_Ctor(&sw_obj->vtable_sub, FieldObj_GetOwnerId(sw_obj), 5);
    sw_obj->vtable_main = g_FieldSwitchVtblMain;
    sw_obj->vtable_sub = g_FieldSwitchVtblSub;
    sw_obj->params = sw_obj->source->param_ptr;
    sw_obj->link_cond = 0;
    sw_obj->switch_state = 0;
    FieldCond_Init(sw_obj->base_cond, sw_obj->params, 1, 1);
    for (slot_idx = 0; slot_idx < 4; slot_idx++)
        sw_obj->link_ids[slot_idx] = -1;
    if (sw_obj->params->linked_id != -1) {
        sw_obj->link_ids[0] = sw_obj->params->linked_id;
        cond_mem = psz_new(8);
        if (cond_mem)
            cond_mem = FieldCond_Init(cond_mem, sw_obj->link_ids, 0, 1);
        sw_obj->link_cond = cond_mem;
    }
    sw_obj->state_a = 0;
    sw_obj->state_mode = 23;
    return sw_obj;
}
