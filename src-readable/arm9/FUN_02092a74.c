// FUN_02092a74 - readable. matched: src/arm9/FUN_02092a74.c
/* Return the 16-bit trigger identifier from a StageTriggerObj (variant A). */
#include <psz_msg_ui.h>

int StageTrigger_GetIdA(StageTriggerObj *trigger)
{
    return trigger->trigger_id;
}
