// FUN_0209b680 - readable. matched: src/arm9/FUN_0209b680.c
/* Initialize a stage container's sub-state block with its object tag, mode parameter, and default flags. */
#include <psz_ui_v5.h>

StageContainerSubState *StageContainerState_Init(StageContainerSubState *sub_state, void *tag_desc, s32 mode_param)
{
    sub_state->state_flags = 1;
    sub_state->reserved_01 = 0;
    sub_state->sub_type_a = 0;
    sub_state->sub_type_b = 0;
    StageObjTag_Copy(&sub_state->obj_tag, tag_desc);
    sub_state->timer_a = 0;
    sub_state->timer_b = 0;
    sub_state->timer_c = 0;
    sub_state->owner_id = STAGE_CONTAINER_OWNER_NONE;
    sub_state->mode_param = mode_param;
    sub_state->flags_19 = 0;
    sub_state->slot_id = STAGE_CONTAINER_SLOT_EMPTY;
    sub_state->flags_1b = 0;
    sub_state->sub_type_a = STAGE_CONTAINER_SUB_TYPE_A;
    sub_state->sub_type_b = STAGE_CONTAINER_SUB_TYPE_B;
    sub_state->state_flags = STAGE_CONTAINER_STATE_READY;
    return sub_state;
}
