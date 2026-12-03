// FUN_02003fa8 - readable. matched: src/arm9/FUN_02003fa8.c
/* Locate the first occurrence of pattern inside text, returning text if pattern is empty (strstr). */
#include <psz_sdk_arm_v3.h>

u8 *MSL_StrStr(const u8 *text, const u8 *pattern)
{
    u32 first;
    const u8 *cursor = text;
    u32 ch_text;

    if (!pattern || !(first = *pattern))
        return SDK_V3_U8_PTR(text);
    ch_text = *cursor++;
    while (ch_text) {
        if (ch_text == first) {
            const u8 *scan = cursor;
            const u8 *needle = pattern + 1;
            u32 ch_pat;
            do {
                ch_pat = *needle++;
                ch_text = *scan++;
            } while (ch_text == ch_pat && ch_text);
            if (!ch_pat)
                return SDK_V3_U8_PTR(cursor - 1);
        }
        ch_text = *cursor++;
    }
    return 0;
}
