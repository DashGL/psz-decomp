// FUN_0209081c - readable. matched: src/arm9/FUN_0209081c.c
/* Return the global SubHudMgr singleton, creating it on first access. */
#include <psz_msg_ui.h>

SubHudMgr *SubHudMgr_GetOrCreate(void)
{
    if (!g_SubHudMgr)
        SubHudMgr_Create();
    return g_SubHudMgr;
}
