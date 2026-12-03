// FUN_0209fd50 - readable. matched: src/arm9/FUN_0209fd50.c
/* Construct a stage key pickup object, bind its predicates, and resolve or allocate its shared pool entry. */
#include <psz_ui_v7.h>

StageKeyObj *StageKeyObj_Ctor(StageKeyObj *key_obj, void *spawn_desc)
{
    s32 pool_idx;
    s32 entry_req;
    StageKeyConfig *cfg_ptr;

    FieldObj_InitBase(key_obj, spawn_desc, STAGE_KEY_OBJ_KIND);
    FieldInteract_Init(&key_obj->interact_vtable, FieldObj_GetObjectId(key_obj), STAGE_KEY_INTERACT_KIND);
    key_obj->vtable = g_StageKeyMainVtable;
    key_obj->interact_vtable = g_StageKeyInteractVtable;
    cfg_ptr = *key_obj->cfg_ref;
    key_obj->config = cfg_ptr;
    FieldPred_Init(key_obj->pred_a, cfg_ptr->pred_a_data, 1, 1);
    FieldPred_Init(key_obj->pred_b, key_obj->config->pred_b_data, 1, 0);
    FieldPred_Init(key_obj->pred_c, key_obj->config->pred_c_data, 1, 1);
    key_obj->state_val = 0;
    key_obj->state_flags = FieldObj_GetStateFlags(key_obj);
    pool_idx = NPC_ACTION_NONE;
    entry_req = key_obj->config->entry_request;
    if (entry_req < 0) {
        u8 *flag_ptr = key_obj->state_flags;
        if (!*flag_ptr) {
            key_obj->shared_entry = StageKeyPool_Acquire(g_StageKeySharedPool, entry_req, &pool_idx);
            *key_obj->state_flags = UIV7_TO_U8(pool_idx) + 1;
        } else
            key_obj->shared_entry = StageKeyPool_GetByIndex(g_StageKeySharedPool, *flag_ptr - 1);
    } else
        key_obj->shared_entry = StageKeyPool_Acquire(g_StageKeySharedPool, entry_req, &pool_idx);
    key_obj->trigger_offset = 0;
    key_obj->trigger_radius = STAGE_KEY_RADIUS;
    return key_obj;
}
