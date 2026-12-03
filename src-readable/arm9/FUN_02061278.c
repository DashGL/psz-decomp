// FUN_02061278 - readable. matched: src/arm9/FUN_02061278.c
/* Return TRUE if the given wireless association ID lies in the valid child range 1..15. */
#include "psz_nitro_arm_v3.h"

s32 MBi_IsValidAid(u32 aid)
{
    return aid >= MB_AID_MIN && aid <= MB_AID_MAX;
}
