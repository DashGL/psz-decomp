// FUN_0200d058 - readable. matched: src/arm9/FUN_0200d058.c
/* Return the 64-bit accumulated tick value stored in the application context. */
#include "psz_arm9_final_a.h"

long long FaApp_GetTotalTicks(void)
{
    return FA_APP_TOTAL_TICKS_S64;
}
