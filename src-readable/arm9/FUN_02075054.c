// FUN_02075054 - readable. matched: src/arm9/FUN_02075054.c
/* Return 1 when the given handle no longer resolves to a live slot in the HandleTable. */
#include <psz_action_ui.h>

int HandleTable_IsHandleExpired(HandleTable *table, int handle)
{
    if (HandleTable_FindSlot(table, handle) == 0)
        return 1;
    return 0;
}
