// FUN_020b0eb4 - readable. matched: src/arm9/FUN_020b0eb4.c
/* Return zero when the actor's model exists and its primary animation is active, otherwise one. */
#include <psz_ui_v3.h>

s32 StageModelActor_IsAnimDoneOrEmpty(StageModelActor *actor)
{
    if (actor->model_handle && Model3D_IsAnimFinished(actor->model_handle, 0))
        return 0;
    return 1;
}
