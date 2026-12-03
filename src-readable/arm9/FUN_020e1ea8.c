// FUN_020e1ea8 - readable. matched: src/arm9/FUN_020e1ea8.c
/* Return the user data pointer stored in the DWC login control block, or 0. */
#include "psz_upper_v4.h"

u32 DwcLogin_GetUserData(void)
{
    DwcLoginWork *work = g_DwcLoginGlobals.ctrl;
    if (work)
        return work->user_data;
    return 0;
}
