// FUN_0209dbcc - readable. matched: src/arm9/FUN_0209dbcc.c
/* Set or clear bit 0 in the global stage flag table for a stage fence trigger event based on its mode. */
#include <psz_ui_v5.h>

void StageFenceTrigger_UpdateBit(StageTriggerEvt *evt)
{
    u8 *flag_byte = StageFlagTable_Lookup(g_StageFlagTable, &evt->tag_id);
    s32 mode = evt->trigger_mode;

    if (!mode)
        *flag_byte |= STAGE_TRIGGER_BIT_OPEN;
    else if (mode == 1)
        *flag_byte &= ~STAGE_TRIGGER_BIT_OPEN;
}
