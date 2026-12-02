// FUN_020c3f34 - readable. matched: src/arm9/FUN_020c3f34.c
/* Compare up to limit signed characters of a and b, returning 0 on NULL or equality. */
#include <psz_core.h>

int PSZ_StrNCmp(const s8 *a, const s8 *b, u32 limit)
{
    u32 i;

    if (a && b) {
        for (i = 1; i <= limit; ++i) {
            if (*a != *b)
                return *a - *b;
            if (!*a && !*b)
                return 0;
            ++a;
            ++b;
        }
    }
    return 0;
}
