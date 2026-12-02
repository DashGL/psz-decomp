// FUN_0203786c - readable. matched: src/arm9/FUN_0203786c.c
/* Bind an owner to a stage state controller and queue its initial state from virtual slot 3. */
#include <psz_stage_v4.h>

#ifdef __cplusplus
extern "C" {
#endif

void StageStateCtrl_BindOwner(StageStateCtrlV4 *ctrl, void *owner_ptr)
{
    ctrl->owner = owner_ptr;
    ctrl->pending = ctrl->GetInitialState();
}

#ifdef __cplusplus
}
#endif
