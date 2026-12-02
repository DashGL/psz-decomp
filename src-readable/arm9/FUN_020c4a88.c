// FUN_020c4a88 - readable. matched: src/arm9/FUN_020c4a88.c
/* Write buf into a save slot via the global SaveCardManager singleton. */
#include <psz_engine_v3.h>

u32 SaveCard_WriteSlotGlobal(u32 slot_idx, void *buf)
{
    SaveCardManager *mgr = g_SaveCardMgr;

    if (mgr && buf)
        return SaveCardMgr_WriteSlot(mgr, slot_idx, buf);
    return 0;
}
