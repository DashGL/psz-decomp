// FUN_0206d2e4 - readable. matched: src/arm9/FUN_0206d2e4.c
/* Validate and encode a 5-field area code into an 8-character formatted string. */
#include <psz_gameplay_v5.h>

s32 AreaCode_FormatString(const AreaCodeFields *code, char *out_buf)
{
    if (!AreaCode_Validate(code))
        return 0;
    {
        s8 ch_a = 0;
        if (!AreaCode_EncodePartA(&ch_a, code->part_a))
            return 0;
        {
            s8 ch_b = 0;
            if (!AreaCode_EncodePartB(&ch_b, code->part_b))
                return 0;
            {
                s8 ch_c = 0;
                if (!AreaCode_EncodePartC(&ch_c, code->part_c))
                    return 0;
                OS_SNPrintf(out_buf, AREA_CODE_BUF_SIZE, g_AreaCodeFmt,
                            code->prefix, GP5_AS_S32(ch_a), GP5_AS_S32(ch_b),
                            GP5_AS_S32(ch_c), code->suffix);
                return 1;
            }
        }
    }
}
