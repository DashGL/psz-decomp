// FUN_020c77cc - readable. matched: src/arm9/FUN_020c77cc.c
/* Duplicate a NUL-terminated string using the GameSpy global allocator. */
#include "psz_upper_v2.h"

char *GsStr_Dup(const char *src_str)
{
    char *copy;
    if (!src_str)
        return 0;
    copy = GsMem_Alloc(Upper2_StrLen(src_str) + 1);
    if (copy)
        Upper2_StrCpy(copy, src_str);
    return copy;
}
