// FUN_0204f4a0 - readable. matched: src/arm9/FUN_0204f4a0.c
/* Forward a stage operation query to the global Mag stage info instance. */
#include <psz_stage_v3.h>

u32 MagMgr_DispatchStageOp(void *unused_mgr, void *arg_a, u32 arg_b, u32 arg_c, u32 arg_d)
{
    return MagStage_DispatchOpV3(MagStage_GetInfoV3(), arg_a, arg_b, arg_c, arg_d);
}
