// FUN_020939d8 - readable. matched: src/arm9/FUN_020939d8.c
/* Look up an area flag entry and set the visited bit when mark_mode is zero. */
#include <psz_msg_ui.h>

void StageAreaTrigger_MarkFlag(StageAreaTrigger *area_trigger)
{
    u8 *flag_entry = AreaFlagTable_GetEntry(g_AreaFlagTable, area_trigger->area_key);

    if (area_trigger->mark_mode == 0)
        *flag_entry |= UI_AREA_FLAG_VISITED;
}
