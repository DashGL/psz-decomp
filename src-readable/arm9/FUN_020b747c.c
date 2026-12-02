// FUN_020b747c - readable. matched: src/arm9/FUN_020b747c.c
/* Deleting destructor for the character stat calculator object. */
#include <psz_engine_v2.h>

void *CharStatCalc_Delete(void *calc)
{
    psz_delete(calc);
    return calc;
}
