// FUN_020a41a0 - readable. matched: src/arm9/FUN_020a41a0.c
/* Resolve the target gate switch from the party actor table and play a positioned sound effect. */
#include <psz_ui_v3.h>

void StageGateSwitch_PlayTargetSfx(StageGateSfxRequest *req)
{
    if (!req->muted) {
        void *slot_obj = PartyActorMgr_GetSlot(g_PartyActorMgr, req->actor_slot_id);

        if (slot_obj) {
            StageGateSwitchObj *gate = StageGateSwitch_CastActiveBase(slot_obj);

            if (gate) {
                UiV3_Vec3U32 sfx_pos = gate->position;

                StageSfx_PlayAtPos(STAGE_GATE_TARGET_SFX_GROUP, STAGE_GATE_TARGET_SFX_ID, &sfx_pos);
            }
        }
    }
}
