// FUN_020c49e8 - readable. matched: src/arm9/FUN_020c49e8.c
/* Read a save slot into buf via the global SaveCardManager singleton. */
#include <psz_engine_v3.h>

u32 SaveCard_ReadSlotGlobal(u32 slot_idx, void *buf)
{
    SaveCardManager *mgr = g_SaveCardMgr;

    if (mgr && buf)
        return SaveCardMgr_ReadSlot(mgr, slot_idx, buf);
    return 0;
}
