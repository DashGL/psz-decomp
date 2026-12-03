// FUN_020dc6d4 - readable. matched: src/arm9/FUN_020dc6d4.c
/* Decode a DWC BM record into a 24-byte stack buffer and re-encode it to the output buffer. */
#include "psz_upper_v3.h"

void DwcBm_DecodeAndStoreRecord(const void *input_rec, void *output_rec)
{
    u8 temp_buf[DWC_BM_DECODED_BUF_LEN];
    DwcBm_DecodeRecord(input_rec, temp_buf);
    DwcBm_EncodeRecord(temp_buf, output_rec);
}
