// FUN_020dad30 - readable. matched: src/arm9/FUN_020dad30.c
/* Return the configuration word from the active DWC AutoConnect work structure. */
#include "psz_upper_v1.h"

u32 DwcAc_GetConfigValue(void)
{
    return g_DwcAcStateTable[3]->config_value;
}
