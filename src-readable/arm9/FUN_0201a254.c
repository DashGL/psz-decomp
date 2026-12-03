// FUN_0201a254 - readable. matched: src/arm9/FUN_0201a254.c
/* Handle the SBC NOP opcode by invoking any registered pre-callback and advancing the cursor. */
#include <psz_sdk_arm_v2.h>

void NNSi_G3dFuncSbc_NOP(NnsV2G3dRS *rs)
{
    if (rs->cb_pre)
        rs->cb_pre(rs);
    rs->cursor++;
}
