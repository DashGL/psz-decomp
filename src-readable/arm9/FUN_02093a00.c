// FUN_02093a00 - readable. matched: src/arm9/FUN_02093a00.c
/* Copy the 3D position vector from a StageTriggerObj (variant B) into out_pos. */
#include <psz_msg_ui.h>

void StageTrigger_GetPositionB(VecFx32 *out_pos, StageTriggerObj *trigger)
{
    *out_pos = trigger->position;
}
