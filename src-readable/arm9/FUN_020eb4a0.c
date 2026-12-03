// FUN_020eb4a0 - readable. matched: src/arm9/FUN_020eb4a0.c
/* Static initializer: clear the primary and secondary UI flag tuples. */
#include "psz_upper_v4.h"

void StaticInit_UiFlagTuples(void)
{
    Upper4_UiFlagTuple_ClearA(g_StaticUiFlagPrimary);
    Upper4_UiFlagTuple_ClearB(g_StaticUiFlagSecondary);
}
