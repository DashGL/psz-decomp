// FUN_020e9628 - readable. matched: src/arm9/FUN_020e9628.c
/* Store the matchmaking user-data word in the matchmaking control block. */
#include "psz_upper_v4.h"

void DwcMatch_SetUserData(u32 value)
{
    g_DwcMatchGlobalsAlt.ctrl->user_data = value;
}
