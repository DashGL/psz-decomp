// FUN_020df484 - readable. matched: src/arm9/FUN_020df484.c
/* Find an HTTP header value and copy it into out_buf if it fits within out_cap bytes. */
#include "psz_upper_v5.h"

s32 DwcHttp_CopyHeaderValue(DwcHttpWork *http, const char *header_name, char *out_buf, s32 out_cap)
{
    const char *header_val = DwcHttp_FindHeaderValue(http, header_name);
    if (!header_val)
        return 0;
    if (Upper5_StrLen(header_val) >= out_cap)
        return 0;
    Upper5_StrCpy(out_buf, header_val);
    return 1;
}
