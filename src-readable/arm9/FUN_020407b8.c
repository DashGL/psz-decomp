// FUN_020407b8 - readable. matched: src/arm9/FUN_020407b8.c
/* Run pre-step camera update and invoke the virtual post-step handler on an orbit camera. */
#include <psz_stage_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void OrbitCamera_StepAndApplyV5(OrbitCameraStepCppV5 *cam)
{
    OrbitCamera_PreStepV5(cam);
    cam->OnPostStep();
}

#ifdef __cplusplus
}
#endif
