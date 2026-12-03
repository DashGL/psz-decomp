// FUN_020a1920 - readable. matched: src/arm9/FUN_020a1920.c
/* Construct a stage terminal object, bind its predicates, and select its interaction radius by stage mode. */
#include <psz_ui_v7.h>

StageTerminalObj *StageTerminalObj_Ctor(StageTerminalObj *term, void *spawn_desc)
{
    s32 stage_mode;
    char stage_name[20];
    u16 radius_val;

    FieldObj_InitBase(term, spawn_desc, STAGE_TERMINAL_OBJ_KIND);
    FieldInteract_Init(&term->interact_vtable, FieldObj_GetObjectId(term), STAGE_TERMINAL_INTERACT_KIND);
    term->vtable = &g_StageTerminalMainVtable;
    term->interact_vtable = &g_StageTerminalInteractVtable;
    term->config = *term->cfg_ref;
    FieldPred_Init(term->pred_a, term->config->pred_a_data, 1, 0);
    FieldPred_Init(term->pred_b, term->config->pred_b_data, 1, 1);
    term->state_a = 0;
    term->alt_mode = 0;
    stage_mode = NPC_ACTION_NONE;
    RoomState_GetStageName(stage_name, g_StageGimmickRoomCtx);
    if (StageName_QueryMode(stage_name, &stage_mode) && stage_mode == 3)
        term->alt_mode = 1;
    radius_val = term->alt_mode ? STAGE_TERMINAL_RADIUS_ALT : STAGE_TERMINAL_RADIUS_STD;
    term->trigger_offset = 0;
    term->trigger_radius = radius_val;
    return term;
}
