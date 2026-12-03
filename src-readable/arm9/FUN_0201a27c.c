// FUN_0201a27c - readable. matched: src/arm9/FUN_0201a27c.c
/* Handle the SBC RET opcode by invoking any registered post-callback and setting the end flag. */
#include <psz_sdk_arm_v2.h>

void NNSi_G3dFuncSbc_RET(NnsV2G3dRS *rs)
{
    if (rs->cb_post)
        rs->cb_post(rs);
    rs->flag |= NNS_G3D_SBC_FLAG_END;
}
