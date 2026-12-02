// FUN_020c3c90 - readable. matched: src/arm9/FUN_020c3c90.c
/* Return 1 if category index is outside the valid [0, 3) range, else 0. */
#include <psz_core.h>

int FUN_020c3c90(void *heads, int category)
{
    if (category < 0 || category >= 3)
        return 1;
    return 0;
}
