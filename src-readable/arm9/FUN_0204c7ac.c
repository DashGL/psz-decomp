// FUN_0204c7ac - readable. matched: src/arm9/FUN_0204c7ac.c
/* Snap the weapon model's primary animation to its final frame and clear active playback. */
#include <psz_stage_v3.h>

void WeaponActor_SnapAnimToEnd(WeaponActorV3 *actor)
{
    void *slot_obj = actor->base.model_obj;
    if (slot_obj) {
        slot_obj = Model3D_GetAnimSlotV3(slot_obj, 0);
        if (slot_obj) {
            AnimSlotCtrl_SetFrameV3(slot_obj, AnimTrack_GetClipDurationFxV3(slot_obj) - 1);
            AnimTrack_ClearPauseFlagV3(slot_obj);
            actor->weapon_flags &= ~WEAPON_ACTOR_FLAG_PLAYING;
        }
    }
}
