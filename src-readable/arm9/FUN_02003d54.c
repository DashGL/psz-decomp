// FUN_02003d54 - readable. matched: src/arm9/FUN_02003d54.c
/* Copy up to count characters from src to dst, NUL-padding any remaining bytes (strncpy). */
#include <psz_sdk_arm_v3.h>

char *crt_strncpy(char *dst, const char *src, u32 count)
{
    char *cursor = dst;

    while (count) {
        if ((*cursor++ = *src++) == '\0') {
            while (--count)
                *cursor++ = '\0';
            break;
        }
        --count;
    }
    return dst;
}
