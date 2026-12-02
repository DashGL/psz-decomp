// FUN_020c472c - readable. matched: src/arm9/FUN_020c472c.c
/* Validate a cartridge save header's 8-byte magic signature and format version. */
#include <psz_engine_v3.h>

s32 SaveCardMgr_CheckHeader(SaveCardManager *mgr, const SaveCardHeader *hdr)
{
    if (crt_memcmp(g_SaveMagicBytes, hdr, SAVE_MAGIC_BYTES))
        return 1;
    if (mgr->format_version != hdr->format_version)
        return 2;
    return 0;
}
