// FUN_0209f908 - readable. matched: src/arm9/FUN_0209f908.c
/* Mark a stage lock-gate trigger's opened flag bit in the global stage flag table when triggered with mode 0. */
#include <psz_ui_v5.h>

void StageLockGateTrigger_MarkOpened(StageTriggerEvt *evt)
{
    if (!evt->trigger_mode) {
        u8 *flag_byte = StageFlagTable_Lookup(g_StageFlagTable, &evt->tag_id);
        *flag_byte |= STAGE_TRIGGER_BIT_OPEN;
    }
}
