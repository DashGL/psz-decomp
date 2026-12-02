// FUN_02093a10 - readable. matched: src/arm9/FUN_02093a10.c
/* Return the 16-bit trigger identifier from a StageTriggerObj (variant B). */
#include <psz_msg_ui.h>

int StageTrigger_GetIdB(StageTriggerObj *trigger)
{
    return trigger->trigger_id;
}
