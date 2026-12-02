// FUN_0209baf0 - readable. matched: src/arm9/FUN_0209baf0.c
/* Apply area damage to the local player when a hazard container triggers against an overlapping player slot. */
#include <psz_ui_v5.h>

void StageContainerObj_ApplyAreaDamage(StageContainerObj *obj)
{
    StageContainerDesc desc = *obj->desc_ptr;
    s32 slot_idx;

    if (!desc.container_kind) {
        for (slot_idx = 0; slot_idx <= STAGE_CONTAINER_PLAYER_SLOTS - 1; slot_idx++) {
            if (StageEffectObj_IsSlotInRange(obj->effect_sub, slot_idx) && PartySlot_GetKind(slot_idx) == 1) {
                void *player_actor = g_LocalPlayerActorRef;
                if (player_actor && PlayerActor_CanTakeHit(player_actor) && FieldActor_IsDownOrLocked(player_actor))
                    PlayerActor_ApplyDamageKind(player_actor, STAGE_CONTAINER_DMG_TYPE);
            }
        }
    }
}
