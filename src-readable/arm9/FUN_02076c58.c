// FUN_02076c58 - readable. matched: src/arm9/FUN_02076c58.c
/* Store a pair of 16-bit parameters onto a stage position sub-object. */
#include <psz_action_ui.h>

StagePosSubObj *StagePosSubObj_SetParams(StagePosSubObj *sub_obj, u32 first_val, u32 second_val)
{
    sub_obj->param_a = first_val;
    sub_obj->param_b = second_val;
    return sub_obj;
}
