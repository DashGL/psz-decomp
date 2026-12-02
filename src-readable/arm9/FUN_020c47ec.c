// FUN_020c47ec - readable. matched: src/arm9/FUN_020c47ec.c
/* Allocate and initialize the SaveCardManager singleton and report whether the card is usable. */
#include <psz_engine_v3.h>

s32 SaveCardMgr_CreateInstance(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)
{
    SaveCardManager *created;

    if (g_SaveCardMgr)
        return 0;
    created = psz_new(SAVE_MGR_ALLOC_SIZE);
    if (created)
        SaveCardMgr_Ctor(created, a0, a1, a2, a3, a4, a5);
    return SaveCardMgr_IsAvailable();
}
