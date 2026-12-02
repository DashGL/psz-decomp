// FUN_020125bc - readable. matched: src/arm9/FUN_020125bc.c
/* Validate that a binary buffer starts with a little-endian v1.0 NARC archive header. */
#include <psz_sdk_arm.h>

s32 NNSi_FndIsValidNarcHeader(const NnsFndNarcHeader *narc_hdr)
{
    if (narc_hdr->signature != NNS_FND_NARC_SIGNATURE)
        return 0;
    if (narc_hdr->byte_order != NNS_FND_NARC_BOM)
        return 0;
    return narc_hdr->version == NNS_FND_NARC_VERSION;
}
