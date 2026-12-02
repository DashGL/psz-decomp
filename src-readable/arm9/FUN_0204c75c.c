// FUN_0204c75c - readable. matched: src/arm9/FUN_0204c75c.c
/* Seek the weapon model's primary animation to its final frame and start reverse playback. */
#include <psz_stage_v3.h>

void WeaponActor_PlayReverseAnim(WeaponActorV3 *actor)
{
    if (actor->base.model_obj) {
        void *anim_slot = Model3D_GetAnimSlotV3(actor->base.model_obj, 0);
        if (anim_slot) {
            AnimSlotCtrl_SetFrameV3(anim_slot, AnimTrack_GetClipDurationFxV3(anim_slot) - 1);
            AnimTrack_EnablePauseFlagV3(anim_slot);
            AnimSlotCtrl_SetSpeedV3(anim_slot, 0u - actor->base.anim_speed);
            actor->weapon_flags &= ~WEAPON_ACTOR_FLAG_PLAYING;
            actor->weapon_flags |= WEAPON_ACTOR_FLAG_REVERSED;
            actor->anim_state = 0;
        }
    }
}
