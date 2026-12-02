// FUN_020c4b20 - readable. matched: src/arm9/FUN_020c4b20.c
/* Write a fresh cartridge save header via the global SaveCardManager singleton. */
#include <psz_engine_v3.h>

u32 SaveCard_FormatHeaderGlobal(void)
{
    SaveCardManager *mgr = g_SaveCardMgr;

    if (mgr)
        return SaveCardMgr_FormatHeader(mgr);
    return 0;
}
