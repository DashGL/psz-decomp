// FUN_02098494 - readable. matched: src/arm9/FUN_02098494.c
/* Classify an actor by role predicate and increment the matching NPC blackboard event counter. */
#include <psz_ui_v6.h>

void NpcPartyAi_RecordActorEvent(NpcPartySlotBank *bank, void *actor, s32 event_kind)
{
    if (event_kind == NPC_EVENT_ACTOR_A) {
        if (UiV6_ActorIsPlayerRole(actor))
            return;
        if (UiV6_ActorIsBossRole(actor)) {
            UiV6_NpcBlackboardAddScore(bank->blackboard, -1, 2, NPC_EVENT_BB_WEIGHT);
            return;
        }
        if (UiV6_ActorIsMiniBossRole(actor)) {
            UiV6_NpcBlackboardAddScore(bank->blackboard, -1, 1, NPC_EVENT_BB_WEIGHT);
            return;
        }
        if (UiV6_ActorIsRangedRole(actor)) {
            UiV6_NpcBlackboardAddScore(bank->blackboard, -1, 5, NPC_EVENT_BB_WEIGHT);
            return;
        }
        if (UiV6_ActorIsSupportRole(actor)) {
            UiV6_NpcBlackboardAddScore(bank->blackboard, -1, 4, NPC_EVENT_BB_WEIGHT);
            return;
        }
        UiV6_NpcBlackboardAddScore(bank->blackboard, -1, 0, NPC_EVENT_BB_WEIGHT);
    } else if (event_kind == NPC_EVENT_ACTOR_B && UiV6_ActorIsPlayerRole(actor))
        UiV6_NpcBlackboardAddScore(bank->blackboard, -1, 3, NPC_EVENT_BB_WEIGHT);
}
