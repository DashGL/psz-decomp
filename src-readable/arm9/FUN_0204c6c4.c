// FUN_0204c6c4 - readable. matched: src/arm9/FUN_0204c6c4.c
/* Start a weapon FX host's primary animation slot and optionally cache the owner's animation length. */
#include <psz_stage_v5.h>

void AuraFxTrailHost_StartAnimV5(AuraFxBaseV5 *fx, s32 sync_owner_len)
{
    AuraFxTrailHostV5 *host = FX_V5_AS_TRAIL_HOST(fx);
    FxModelObjV5 *fx_model = fx->model;

    if (fx_model && fx->anim_slot_id != STAGE_V5_U16_NONE) {
        void *anm = Model3D_GetAnimCtrlV5(fx_model, 0);
        if (anm) {
            void *zone_mgr;
            AnimSlot_SetFrameV5(anm, 0);
            AnimSlot_StartV5(anm);
            AnimSlot_SetSpeedV5(anm, fx->step_speed);
            zone_mgr = g_StageZoneMgrV5;
            if (zone_mgr) {
                StageZoneMgr_BindAnimV5(zone_mgr, fx_model, fx->anim_slot_id, STAGE_V5_U16_NONE);
                host->anim_flags |= FX_V5_FLAG_BIT1;
                if (sync_owner_len) {
                    PlayerActorV5 *owner;
                    host->anim_flags |= FX_V5_FLAG_BIT2;
                    host->owner_anim_len = 0;
                    owner = BattleActor_FindByIdV5(fx->owner_id);
                    if (owner) {
                        PlayerModel3DV5 *owner_model = owner->model;
                        if (owner_model) {
                            anm = Model3D_GetAnimCtrlV5(owner_model, 0);
                            if (anm)
                                host->owner_anim_len = AnimSlot_GetLengthV5(anm);
                        }
                    }
                }
            }
        }
    }
}
