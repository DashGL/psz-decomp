// FUN_0209d6e4 - readable. matched: src/arm9/FUN_0209d6e4.c
/* Set the opened flag bit in the global stage flag table when a stage door trigger event fires with mode 0. */
#include <psz_ui_v5.h>

void StageDoorTrigger_MarkTriggered(StageTriggerEvt *evt)
{
    if (!evt->trigger_mode) {
        u8 *flag_byte = StageFlagTable_Lookup(g_StageFlagTable, &evt->tag_id);
        *flag_byte |= STAGE_TRIGGER_BIT_OPEN;
    }
}
