// FUN_02021330 - readable. matched: src/arm9/FUN_02021330.c
/* Set the CPS global host configuration field. */
#include "psz_nns_arm_v3.h"

void CPSi_SetHostConfigFlag(s32 config_val)
{
    g_CpsStateCfg.host_config = config_val;
}
