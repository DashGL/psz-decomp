// FUN_02092a64 - readable. matched: src/arm9/FUN_02092a64.c
/* Copy the 3D position vector from a StageTriggerObj (variant A) into out_pos. */
#include <psz_msg_ui.h>

void StageTrigger_GetPositionA(VecFx32 *out_pos, StageTriggerObj *trigger)
{
    *out_pos = trigger->position;
}
