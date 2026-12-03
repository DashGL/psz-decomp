// FUN_0201bdc0 - readable. matched: src/arm9/FUN_0201bdc0.c
/* Execute an SBC shape command (SHP): run pre/post callbacks, submit display list, and advance cursor. */
#include <psz_sdk_arm_v3.h>

void NNSi_G3dFuncSbc_SHP(NnsV3G3dRS *rs)
{
    s32 timing = rs->cb_vec ? rs->cb_timing : 0;
    u32 skip_draw;

    if (timing == NNS_V3_G3D_SBC_CB_BEFORE) {
        rs->flag &= ~NNS_V3_G3D_SBC_FLAG_SKIP;
        rs->cb_vec(rs);
        timing = rs->cb_vec ? rs->cb_timing : 0;
        skip_draw = rs->flag & NNS_V3_G3D_SBC_FLAG_SKIP;
    } else
        skip_draw = 0;
    if ((rs->flag & NNS_V3_G3D_SBC_FLAG_OPT_SKIP) == 0 && !skip_draw) {
        u8 *cmd = rs->cmd;
        u32 dl_offset = NNS_V3_G3D_READ_U32_LE(cmd + 1);
        u32 dl_size = NNS_V3_G3D_READ_U32_LE(cmd + 5);
        NNS_G3dGeSendDL(SDK_V3_U32_PTR(cmd + dl_offset), dl_size);
    }
    if (timing == NNS_V3_G3D_SBC_CB_AFTER) {
        rs->flag &= ~NNS_V3_G3D_SBC_FLAG_SKIP;
        rs->cb_vec(rs);
    }
    rs->cmd += NNS_V3_G3D_SBC_SHP_CMD_LEN;
}
