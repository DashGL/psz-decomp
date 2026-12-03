// FUN_020d864c - readable. matched: src/arm9/FUN_020d864c.c
/* Case-insensitively compare two indirect ServerBrowsing key strings, returning 1 if either is NULL. */
#include "psz_upper_v3.h"

s32 SbServer_CompareKeyNames(const char **lhs, const char **rhs)
{
    if (!*lhs || !*rhs)
        return 1;
    return Upper_StrCaseCmp(*lhs, *rhs);
}
