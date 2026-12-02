// FUN_020c4fb8 - readable. matched: src/arm9/FUN_020c4fb8.c
/* Overwrite the 16-byte save header at cartridge offset 0 with zeroes. */
#include <psz_engine_v3.h>

void SaveCard_EraseHeaderGlobal(void)
{
    if (g_SaveCardMgr) {
        SaveCardHeader zero_hdr;
        MI_CpuFill8(&zero_hdr, 0, SAVE_HEADER_BYTES);
        SaveCard_WriteRaw(g_SaveCardMgr, 0, &zero_hdr, SAVE_HEADER_BYTES);
    }
}
