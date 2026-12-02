// FUN_020c4b38 - readable. matched: src/arm9/FUN_020c4b38.c
/* Verify backup card readiness and write the 16-byte save magic and version header at offset 0. */
#include <psz_engine_v3.h>

s32 SaveCardMgr_FormatHeader(SaveCardManager *mgr)
{
    SaveCardHeader header;

    if (!SaveCard_VerifyReady())
        return 0;
    MI_CpuFill8(&header, 0, SAVE_HEADER_BYTES);
    MI_CpuCopy8(g_SaveMagicBytes, &header, SAVE_MAGIC_BYTES);
    header.format_version = mgr->format_version;
    return SaveCard_WriteRaw(mgr, 0, &header, SAVE_HEADER_BYTES);
}
