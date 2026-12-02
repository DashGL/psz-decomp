// FUN_020c4870 - readable. matched: src/arm9/FUN_020c4870.c
/* Read a save slot with extended options via the global SaveCardManager singleton. */
#include <psz_engine_v3.h>

u32 SaveCard_ReadSlotGlobalEx(u32 slot_idx, void *buf, u32 option)
{
    SaveCardManager *mgr = g_SaveCardMgr;

    if (mgr && buf)
        return SaveCardMgr_ReadSlotEx(mgr, slot_idx, buf, option);
    return 0;
}
