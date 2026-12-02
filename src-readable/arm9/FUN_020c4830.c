// FUN_020c4830 - readable. matched: src/arm9/FUN_020c4830.c
/* Destroy the active SaveCardManager singleton through its virtual destructor. */
#include <psz_engine_v3.h>

void SaveCardMgr_DestroyInstance(void)
{
    SaveCardManager *mgr = g_SaveCardMgr;
    ENG3_SAFE_VTABLE_DESTROY_2X(mgr);
}
