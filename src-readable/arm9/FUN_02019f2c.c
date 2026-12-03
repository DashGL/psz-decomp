// FUN_02019f2c - readable. matched: src/arm9/FUN_02019f2c.c
/* Execute NitroSystem G3D Structure Byte Code commands until the SBC end flag is raised. */
#include <psz_sdk_arm_v2.h>

void NNSi_G3dDrawSbcLoop(NnsV2G3dRS *rs)
{
    u32 opcode;

    do {
        rs->flag &= ~NNS_G3D_SBC_FLAG_SKIP;
        opcode = *rs->cursor;
        g_NnsG3dSbcFuncTable[opcode & NNS_G3D_SBC_OP_MASK](rs, opcode & NNS_G3D_SBC_OPT_MASK);
    } while (!(rs->flag & NNS_G3D_SBC_FLAG_END));
}
