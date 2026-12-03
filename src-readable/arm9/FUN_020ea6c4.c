// FUN_020ea6c4 - readable. matched: src/arm9/FUN_020ea6c4.c
/* Return a pointer to the static DWC configuration byte buffer. */
#include "psz_upper_v1.h"

void *DwcConfig_GetStaticBuf(void)
{
    return g_DwcStaticConfigBuf;
}
