// FUN_020734f4 - readable. matched: src/arm9/FUN_020734f4.c
/* Return a pointer to the global four-slot ZoneCard table. */
#include <psz_action_ui.h>

ZoneCardEntry *ZoneCard_GetGlobalTable(void)
{
    return g_ZoneCardTable;
}
