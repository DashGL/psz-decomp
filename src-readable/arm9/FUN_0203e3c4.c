// FUN_0203e3c4 - readable. matched: src/arm9/FUN_0203e3c4.c
/* Reset player combo state, refresh the three quest tracker bank slots, and hide/reset the shadow FX. */
#include <psz_stage_v4.h>

void PlayerActor_ResetComboAndQuest(PlayerActorV4 *actor)
{
    PlayerActor_ResetComboStateV4(actor);
    QuestTracker_SetBankSlotV4(QuestTracker_GetInstanceV4(), actor->quest_bank_a, 0);
    QuestTracker_SetBankSlotV4(QuestTracker_GetInstanceV4(), actor->quest_bank_b, 1);
    QuestTracker_SetBankSlotV4(QuestTracker_GetInstanceV4(), actor->quest_bank_c, 2);
    if (actor->shadow_fx) {
        TechSpawnObj_SetVisibleV4(actor->shadow_fx, 0);
        TechSpawnObj_ResetV4(actor->shadow_fx);
    }
}
