// FUN_020dd724 - readable. matched: src/arm9/FUN_020dd724.c
/* Return 1 if DWC user data has a valid login ID and a positive GameSpy profile ID. */
#include "psz_upper_v3.h"

u32 DwcAcc_HasValidProfile(const DwcUserData *userdata)
{
    if (DwcAcc_IsLoginIdValid(&userdata->login_id) && userdata->gs_profile_id > 0)
        return 1;
    return 0;
}
