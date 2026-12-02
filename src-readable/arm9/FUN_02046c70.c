// FUN_02046c70 - readable. matched: src/arm9/FUN_02046c70.c
/* Populate a stack CombatFxIndexedReq with kind and one indexed parameter, then submit it. */
#include <psz_combat.h>

void *CombatFx_DispatchIndexedParam(u32 fx_kind, u32 param_val, s32 slot_idx)
{
    CombatFxIndexedReq req_buf;

    CombatFxReq_Init(&req_buf);
    req_buf.kind = fx_kind;
    req_buf.values[slot_idx] = param_val;
    return CombatFx_SubmitReq(&req_buf);
}
