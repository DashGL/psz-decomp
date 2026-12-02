// FUN_020495e0 - readable. matched: src/arm9/FUN_020495e0.c
/* Allocate, construct, and initialize a 0x19c-byte FX object variant B. */
#include <psz_stage_ext.h>

u32 *FxObjB_Create(s32 init_a, s32 init_b)
{
    u32 *fx_obj = psz_new(FX_OBJ_B_ALLOC_SIZE);
    if (fx_obj)
        fx_obj = StageExt_FxObjBCtor(fx_obj);
    if (fx_obj)
        StageExt_FxObjBInit(fx_obj, init_a, init_b);
    return fx_obj;
}
