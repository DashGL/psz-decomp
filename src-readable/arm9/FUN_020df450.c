// FUN_020df450 - readable. matched: src/arm9/FUN_020df450.c
/* Find an HTTP header value, Base64-decode it into out_buf, and NUL-terminate when space allows. */
#include "psz_upper_v5.h"

u32 DwcHttp_DecodeHeaderValue(DwcHttpWork *http, const char *header_name, char *out_buf, u32 out_cap)
{
    const char *raw_val = DwcHttp_FindHeaderValue(http, header_name);
    if (!raw_val)
        return 0;
    u32 decoded_len = DwcHttp_Base64Decode(raw_val, Upper5_StrLen(raw_val), out_buf, out_cap);
    if (decoded_len != ~0u && decoded_len < out_cap)
        out_buf[decoded_len] = 0;
    return decoded_len;
}
