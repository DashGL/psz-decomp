// FUN_020dc6ac - readable. matched: src/arm9/FUN_020dc6ac.c
/* Decode a 24-byte DWC BM record and check whether its SSID prefix matches 'NDWCSHAP'. */
#include "psz_upper_v3.h"

s32 DwcBm_IsSharedApSsid(const void *encoded_rec)
{
    u8 decoded_buf[DWC_BM_DECODED_BUF_LEN];
    DwcBm_DecodeRecord(encoded_rec, decoded_buf);
    return Upper_MemCmp(decoded_buf, g_DwcBmSharedApSsid, DWC_BM_SSID_PREFIX_LEN) == 0;
}
