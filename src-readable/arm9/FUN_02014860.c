// FUN_02014860 - readable. matched: src/arm9/FUN_02014860.c
/* Set the X, Y, and Z translation components on the top of the 2D renderer matrix stack. */
#include <psz_sdk_arm_v2.h>

void NNS_G2dSetTrans(fx32 pos_x, fx32 pos_y, fx32 pos_z)
{
    u32 stack_pos = NNS_V2_U32(g_NnsG2dRndState.mtx_stack_pos);

    g_NnsG2dMtxTrans2D[stack_pos].tx = pos_x;
    g_NnsG2dMtxTrans2D[stack_pos].ty = pos_y;
    if (!g_NnsG2dRndState.flag_2d_only) {
        g_NnsG2dMtxTrans3D[stack_pos].tx = pos_x;
        g_NnsG2dMtxTrans3D[stack_pos].ty = pos_y;
    }
    g_NnsG2dMtxZStack[stack_pos] = pos_z;
}
