// FUN_020df248 - readable. matched: src/arm9/FUN_020df248.c
/* Parse a DWC HTTP response's status code, headers, and key=value body pairs into the header table while restoring delimiters. */
#include "psz_arm9_final_d.h"

int FdDwcHttp_ParseResponse(FdDwcHttpCtx *http, int status_only)
{
    FdDwcHttpTable table;
    s8 saved_key, saved_val;
    s8 *input, *end_ptr, *split_ptr, *status_ptr, *cursor, *key_end, *val_ptr, *val_end;
    s8 saved_status;

    table.capacity = 32;
    table.entries = http->header_entries;
    table.count = 0;
    MI_CpuFill8(table.entries, 0, 256);
    input = http->resp_buf;
    split_ptr = FD_AS_PTR_AS(s8, FdCrt_StrStr(FD_AS_CCHAR_PTR(input), FD_AS_CCHAR_PTR(FdDwcHttp_DoubleCrlfDat)));
    if (!split_ptr)
        return 0;
    end_ptr = split_ptr + 4 + FdCrt_StrLen(FD_AS_CCHAR_PTR(split_ptr + 4));
    cursor = FD_AS_PTR_AS(s8, FdCrt_StrStr(FD_AS_CCHAR_PTR(input), FD_AS_CCHAR_PTR(FdDwcHttp_SpaceDat)));
    if (!cursor)
        return 0;
    status_ptr = cursor + 1;
    saved_status = status_ptr[3];
    status_ptr[3] = 0;
    if (FdDwcHttp_InsertHeader(http, &table, FdDwcHttp_StatusKeyDat, status_ptr) != 1) {
        status_ptr[3] = saved_status;
        return 0;
    }
    status_ptr[3] = saved_status;
    if (status_only == 1 || crt_memcmp(status_ptr, FdDwcHttp_Status200Dat, 3))
        return 1;
    cursor = FD_AS_PTR_AS(s8, FdCrt_StrStr(FD_AS_CCHAR_PTR(status_ptr + 4), FD_AS_CCHAR_PTR(FdDwcHttp_CrlfDat)));
    if (!cursor)
        return 0;
    cursor += 2;
    while (cursor[0] != 13 && cursor[1] != 10) {
        key_end = FD_AS_PTR_AS(s8, FdCrt_StrStr(FD_AS_CCHAR_PTR(cursor), FD_AS_CCHAR_PTR(FdDwcHttp_HeaderSepDat)));
        if (!key_end)
            break;
        saved_key = *key_end;
        val_ptr = key_end + 2;
        *key_end = 0;
        val_end = FD_AS_PTR_AS(s8, FdCrt_StrStr(FD_AS_CCHAR_PTR(val_ptr), FD_AS_CCHAR_PTR(FdDwcHttp_CrlfDat)));
        if (!val_end) {
            *key_end = saved_key;
            break;
        }
        saved_val = *val_end;
        *val_end = 0;
        if (FdDwcHttp_InsertHeader(http, &table, cursor, val_ptr) != 1) {
            *key_end = saved_key;
            *val_end = saved_val;
            return 0;
        }
        cursor = val_ptr + FdCrt_StrLen(FD_AS_CCHAR_PTR(val_ptr)) + 2;
        *key_end = saved_key;
        *val_end = saved_val;
    }
    cursor = split_ptr + 4;
    while (FD_AS_U32(cursor) < FD_AS_U32(end_ptr)) {
        key_end = FD_AS_PTR_AS(s8, FdCrt_StrStr(FD_AS_CCHAR_PTR(cursor), FD_AS_CCHAR_PTR(FdDwcHttp_BodyEqDat)));
        if (!key_end)
            break;
        saved_key = *key_end;
        *key_end = 0;
        val_ptr = key_end + 1;
        val_end = FD_AS_PTR_AS(s8, FdCrt_StrStr(FD_AS_CCHAR_PTR(val_ptr), FD_AS_CCHAR_PTR(FdDwcHttp_BodyAmpDat)));
        if (!val_end)
            val_end = FD_AS_PTR_AS(s8, FdCrt_StrStr(FD_AS_CCHAR_PTR(val_ptr), FD_AS_CCHAR_PTR(FdDwcHttp_CrlfDat)));
        if (val_end) {
            saved_val = *val_end;
            *val_end = 0;
        }
        if (FdDwcHttp_InsertHeader(http, &table, cursor, val_ptr) != 1) {
            *key_end = saved_key;
            if (val_end)
                *val_end = saved_val;
            return 0;
        }
        cursor = val_ptr + FdCrt_StrLen(FD_AS_CCHAR_PTR(val_ptr)) + 1;
        *key_end = saved_key;
        if (val_end)
            *val_end = saved_val;
    }
    return 1;
}
