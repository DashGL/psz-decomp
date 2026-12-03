// FUN_020c830c - readable. matched: src/arm9/FUN_020c830c.c
/* Return the current runtime state word from the global GameSpy Core context. */
#include "psz_upper_v1.h"

u32 GsCore_GetState(void)
{
    return GsCore_GetContext()->state;
}
