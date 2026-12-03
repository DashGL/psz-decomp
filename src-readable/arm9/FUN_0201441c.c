// FUN_0201441c - readable. matched: src/arm9/FUN_0201441c.c
/* End a NitroSystem 2D renderer pass, popping the GX matrix and clearing active renderer state. */
#include <psz_sdk_arm_v2.h>

void NNS_G2dEndRendering(void)
{
    u32 active_flags;
    NnsV2G2dRndInstance *rnd_inst;

    NNS_V2_REG_MTX_POP = 1;
    rnd_inst = g_NnsG2dRndState.cur_rnd;
    active_flags = rnd_inst->render_flags;
    if (active_flags) {
        if (active_flags & NNS_G2D_RND_FLAG_2D_ONLY)
            g_NnsG2dRndState.flag_2d_only = 0;
        if (active_flags & NNS_G2D_RND_FLAG_CORE_ACTIVE) {
            rnd_inst->surface_active = 0;
            NNS_G2dRndCoreEndRendering();
        }
        g_NnsG2dRndState.cur_rnd->render_flags = 0;
    }
    g_NnsG2dRndState.cur_rnd = 0;
}
