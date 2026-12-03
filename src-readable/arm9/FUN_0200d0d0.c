// FUN_0200d0d0 - readable. matched: src/arm9/FUN_0200d0d0.c
/* Convert the accumulated millisecond play timer into whole elapsed seconds. */
#define FA_SELF_0200D0D0
#include "psz_arm9_final_a.h"

unsigned int FaApp_GetPlayTimeSeconds(void)
{
    return FaDiv_U32(FA_APP_PLAYTIME_MS_U32, FA_MS_PER_SECOND);
}
