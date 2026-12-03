// FUN_020057d0 - readable. matched: src/arm9/FUN_020057d0.c
/* Parse a signed 32-bit integer from a C string with overflow clamping and errno update (strtol). */
#include "psz_sdk_arm_v4.h"

s32 MSL_StrToL(const char *input_str, char **end_ptr, s32 radix)
{
    s32 consumed, is_neg, did_overflow;
    MslV4StrScanState scan_state;
    u32 parsed_mag;

    scan_state.str = input_str;
    scan_state.count = 0;
    parsed_mag = MSL_V4_ScanUInt(radix, MSL_V4_INT_MAX, MSL_V4_StringReadChar,
                                 &scan_state, &consumed, &is_neg, &did_overflow);
    if (end_ptr)
        *end_ptr = SDK_V4_CHAR_PTR(input_str) + consumed;
    if (did_overflow || (!is_neg && parsed_mag > MSL_V4_INT_MAX) ||
        (is_neg && parsed_mag > MSL_V4_INT_MIN_U32)) {
        parsed_mag = is_neg ? MSL_V4_INT_MIN_U32 : MSL_V4_INT_MAX;
        g_MslV4Errno = MSL_V4_ERANGE;
        return SDK_V4_S32(parsed_mag);
    }
    if (is_neg)
        parsed_mag = SDK_V4_U32(-SDK_V4_S32(parsed_mag));
    return SDK_V4_S32(parsed_mag);
}
