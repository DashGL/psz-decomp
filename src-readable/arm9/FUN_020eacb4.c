// FUN_020eacb4 - readable. matched: src/arm9/FUN_020eacb4.c
/* Load the active NVRAM configuration descriptor and check whether it matches mode. */
#include "psz_upper_v4.h"

s32 DwcNvram_CheckActiveConfig(s32 mode)
{
    s32 config_info[5];
    if (!Upper4_DwcNvram_LoadConfigInfo(config_info))
        return 0;
    if (Upper4_DwcNvram_MatchConfig(config_info, mode))
        return 1;
    return 0;
}
