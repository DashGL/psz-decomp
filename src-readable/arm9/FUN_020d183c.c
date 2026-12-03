// FUN_020d183c - readable. matched: src/arm9/FUN_020d183c.c
/* Copy up to max_len characters into dest and guarantee a trailing NUL byte. */
#include "psz_upper_v5.h"

void Gpi_StrZCpy(char *dest, const char *src, s32 max_len)
{
    if (!dest)
        Upper5_AssertFail(g_GpiAssertDestExpr, g_GpiAssertUtilFile, g_GpiAssertStrzcpyFunc, GPI_STRZCPY_ASSERT_DEST_LINE);
    if (!src)
        Upper5_AssertFail(g_GpiAssertSrcExpr, g_GpiAssertUtilFile, g_GpiAssertStrzcpyFunc, GPI_STRZCPY_ASSERT_SRC_LINE);
    Upper5_StrNCpy(dest, src, max_len);
    *(dest + max_len - 1) = 0;
}
