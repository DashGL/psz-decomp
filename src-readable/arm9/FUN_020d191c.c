// FUN_020d191c - readable. matched: src/arm9/FUN_020d191c.c
/* Extract the delimited value for a given key from a GP command string into value_out. */
#include "psz_upper_v9.h"

s32 Gpi_ValueForKey(const char *command, const char *key, char *value_out, s32 max_len)
{
    char delim;
    char *match;
    s32 idx;
    if (!command)
        Upper9_AssertFail(g_GpiAssertCmdExpr, g_GpiUtilFileStr, g_GpiValForKeyFuncStr, GPI_ASSERT_VAL_CMD_LINE);
    if (!key)
        Upper9_AssertFail(g_GpiAssertKeyExpr, g_GpiUtilFileStr, g_GpiValForKeyFuncStr, GPI_ASSERT_VAL_KEY_LINE);
    if (!value_out)
        Upper9_AssertFail(g_GpiAssertValExpr, g_GpiUtilFileStr, g_GpiValForKeyFuncStr, GPI_ASSERT_VAL_OUT_LINE);
    if (max_len <= 0)
        Upper9_AssertFail(g_GpiAssertLenExpr, g_GpiUtilFileStr, g_GpiValForKeyFuncStr, GPI_ASSERT_VAL_LEN_LINE);
    delim = *key;
    match = Upper9_StrStr(command, key);
    if (!match)
        return 0;
    match += Upper9_StrLen(key);
    {
        char ch;
        for (idx = 0; idx < max_len - 1 && (ch = match[idx]) && ch != delim; idx++)
            value_out[idx] = ch;
    }
    value_out[idx] = 0;
    return 1;
}
