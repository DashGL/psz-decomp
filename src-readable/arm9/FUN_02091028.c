// FUN_02091028 - readable. matched: src/arm9/FUN_02091028.c
/* Look up a UI menu resource handle by index in the global menu resource ID table. */
#include <psz_msg_ui.h>

void *UiMenuTable_GetEntry(void *unused_ctx, u32 entry_idx)
{
    return UiMenuTable_ResolveResource(g_UiMenuResourceIds[entry_idx], -1);
}
