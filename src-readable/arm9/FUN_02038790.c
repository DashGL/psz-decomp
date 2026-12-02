// FUN_02038790 - readable. matched: src/arm9/FUN_02038790.c
/* Return 1 when the player actor has a model whose primary animation slot has a non-zero frame. */
#include <psz_stage_v4.h>

s32 PlayerActor_HasActiveAnimFrame(PlayerActorV4 *actor)
{
    void *model = actor->model_obj;
    if (model && Model3D_GetAnimFrameV4(model, 0))
        return 1;
    return 0;
}
