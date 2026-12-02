// FUN_0204a618 - readable. matched: src/arm9/FUN_0204a618.c
/* Forward an FX emitter creation call, discarding the unused manager receiver pointer. */
#include <psz_stage_ext.h>

void *FxEmitter_ForwardCreate(void *mgr_unused, void *desc_ptr, void *owner_ptr, void *extra_ptr)
{
    return StageExt_FxEmitterCreate(desc_ptr, owner_ptr, extra_ptr);
}
