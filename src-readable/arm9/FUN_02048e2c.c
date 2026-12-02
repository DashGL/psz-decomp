// FUN_02048e2c - readable. matched: src/arm9/FUN_02048e2c.c
/* Allocate, construct, and initialize a 0x108-byte FX object variant A. */
#include <psz_stage_ext.h>

u32 *FxObjA_Create(s32 init_a, s32 init_b)
{
    u32 *fx_obj = psz_new(FX_OBJ_A_ALLOC_SIZE);
    if (fx_obj)
        fx_obj = StageExt_FxObjACtor(fx_obj);
    if (fx_obj)
        StageExt_FxObjAInit(fx_obj, init_a, init_b);
    return fx_obj;
}
