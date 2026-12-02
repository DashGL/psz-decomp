// FUN_0204c11c - readable. matched: src/arm9/FUN_0204c11c.c
/* Play an aura node's sound effect in 3D or 2D depending on owner tracking and local-player status. */
#include <psz_stage_v5.h>

void AuraFxBase_PlayPositionedSfxV5(AuraFxBaseV5 *fx)
{
    VecFx32 sfx_pos = fx->pos;
    s32 play_3d = 1;

    if (fx->state == 1) {
        PlayerActorV5 *owner = BattleActor_FindByIdV5(fx->owner_id);
        if (owner) {
            VecFx32 owner_pos;
            vec3_copy(&owner_pos, &owner->pos);
            sfx_pos = owner_pos;
        }
    }
    if (fx->flags & FX_V5_FLAG_FOLLOW_ACTOR) {
        if (BattleActor_IsLocalPlayerV5(fx->owner_id))
            play_3d = 0;
        else if (!BattleActor_GetTargetPosV5(&sfx_pos, fx->owner_id, 0))
            sfx_pos = fx->pos;
    }
    if (play_3d)
        FxAudio_Play3DV5(fx->sfx_bank, fx->sfx_id, &sfx_pos, fx->sfx_prio);
    else
        FxAudio_Play2DV5(fx->sfx_bank, fx->sfx_id, fx->sfx_prio, 0, 0);
}
