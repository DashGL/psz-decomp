// FUN_02038774 - readable. matched: src/arm9/FUN_02038774.c
/* Return 1 while the PlayerActor's slot-0 animation is still playing (or no model). */
#include <psz_player.h>

int PlayerBase_IsAnimPlaying(PlayerActor *actor)
{
    PlayerModel3D *model = actor->model;

    if (model && Model3D_IsAnimFinished(model, 0))
        return 0;
    return 1;
}
