// FUN_02090834 - readable. matched: src/arm9/FUN_02090834.c
/* Return 1 when the global SubHudMgr singleton exists, otherwise 0. */
#include <psz_msg_ui.h>

int SubHudMgr_Exists(void)
{
    if (g_SubHudMgr)
        return 1;
    return 0;
}
