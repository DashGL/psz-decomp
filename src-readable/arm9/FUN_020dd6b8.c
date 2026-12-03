// FUN_020dd6b8 - readable. matched: src/arm9/FUN_020dd6b8.c
/* Validate the embedded login ID record at offset +0x10 of a DWC user data block. */
#include "psz_upper_v1.h"

u32 DwcAcc_ValidateUserData(const DwcUserData *userdata)
{
    return DwcAcc_ValidateLoginId(&userdata->login_id);
}
