// FUN_0209baac - readable. matched: src/arm9/FUN_0209baac.c
/* Initialize a stage container's animation timer to 0 and map its descriptor subtype to visual state 0x0e..0x11. */
#include <psz_ui_v6.h>

#pragma opt_dead_assignments off
void StageContainer_InitVisualState(StageContainerObj *container)
{
    s32 visual_state = STAGE_CONT_STATE_TYPE0;
    StageContainerDesc desc_copy = *container->desc;

    if (desc_copy.sub_bytes[2] == 0)
        visual_state = STAGE_CONT_STATE_TYPE0;
    else if (desc_copy.sub_bytes[2] == 1)
        visual_state = STAGE_CONT_STATE_TYPE1;
    else if (desc_copy.sub_bytes[2] == 2)
        visual_state = STAGE_CONT_STATE_TYPE2;
    else if (desc_copy.sub_bytes[2] == 3)
        visual_state = STAGE_CONT_STATE_TYPE3;
    container->anim_timer = 0;
    container->visual_state = visual_state;
}
