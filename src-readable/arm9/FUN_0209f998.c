// FUN_0209f998 - readable. matched: src/arm9/FUN_0209f998.c
/* Construct a stage time-dial object and initialize both its current and target dial angles. */
#include <psz_ui_v5.h>

StageTimeDialObj *StageTimeDialObj_Ctor(StageTimeDialObj *dial, void *spawn_desc)
{
    u32 initial_angle;

    StageObj_Ctor(dial, spawn_desc, STAGE_TIME_DIAL_TYPE_ID);
    dial->vtable = g_StageTimeDialVtable;
    dial->desc_word = *dial->desc_holder;
    dial->cur_angle = 0;
    dial->target_angle = 0;
    initial_angle = StageTimeDialObj_CalcTargetAngle(dial);
    dial->cur_angle = initial_angle;
    dial->target_angle = initial_angle;
    return dial;
}
