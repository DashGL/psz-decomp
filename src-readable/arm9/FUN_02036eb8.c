// FUN_02036eb8 - readable. matched: src/arm9/FUN_02036eb8.c
/* Destroy and clear the stage actor's attached effect child if present. */
#include <psz_stage_v2.h>

void StageActor_ReleaseFxChild(StageActorV2 *actor)
{
    StageActorFxChild *fx_node = actor->fx_child;
    if (fx_node) {
        FxChild_DestroyVirtual(fx_node);
        actor->fx_child = 0;
    }
}
