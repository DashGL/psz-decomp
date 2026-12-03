// FUN_020d8078 - readable. matched: src/arm9/FUN_020d8078.c
/* Compare two indirect ServerBrowsing key string pointers case-insensitively. */
#include "psz_upper_v1.h"

s32 SbKey_CompareIndirect(const char **lhs, const char **rhs)
{
    return Upper_StrCaseCmp(*lhs, *rhs);
}
