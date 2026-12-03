// FUN_020df414 - readable. matched: src/arm9/FUN_020df414.c
/* Look up an HTTP response header value by exact label name in the 32-slot header table. */
#include "psz_upper_v5.h"

const char *DwcHttp_FindHeaderValue(DwcHttpWork *http, const char *header_name)
{
    s32 hdr_idx = 0;
    DwcHttpWork *cursor = http;
    for (; hdr_idx < DWC_HTTP_MAX_HEADERS; hdr_idx++, cursor = UPPER5_NEXT_HEADER_WORK(cursor)) {
        const char *label = cursor->headers[0].label;
        if (!label)
            break;
        if (!Upper5_StrCmp(header_name, label))
            return http->headers[hdr_idx].value;
    }
    return 0;
}
