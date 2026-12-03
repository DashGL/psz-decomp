// FUN_02098bc8 - readable. matched: src/arm9/FUN_02098bc8.c
/* Advance an AI action runner's state machine (states 0..11), monitoring its actor's action completion and transitions. */
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

void G8AiRunner_Update(G8AiActionRunner *runner)
{
    G8AiRunnerActor *actor = G8_AS_AI_RUNNER_ACTOR(G8PartyActor_FindById(runner->field_00));
    if (actor) {
        if (G8ActionActor_IsLocked(actor)) {
            runner->state = 0;
            return;
        }
        switch (runner->state) {
        case 0:
            break;
        case 1:
            if (actor->can_act() && !G8Unit_IsBusy(actor))
                FieldActor_SyncHeadingAndPos(G8_AS_HEADING_SYNC_ACTOR(actor));
            break;
        case 2: {
            void *ally = G8AiHandle_GetActor(runner);
            if (ally) {
                if (G8AiActor_IsActionQueued(ally))
                    runner->state = 3;
                else if (!G8Actor_IsAttacking(ally))
                    runner->state = 0;
            }
            break;
        }
        case 3: {
            void *ally = G8AiHandle_GetActor(runner);
            if (ally && !G8AiActor_IsActionQueued(ally))
                runner->state = 4;
            break;
        }
        case 4:
            if (!G8Actor_IsAttacking(actor))
                runner->state = 0;
            break;
        case 5:
            if (actor->actor_state != 0x12)
                runner->state = 0;
            break;
        case 6:
            if (!G8Actor_IsActionActive(actor))
                runner->state = 0;
            break;
        case 7:
            if (!G8Actor_IsUsingSkill(actor))
                runner->state = 0;
            break;
        case 8:
            if (actor->actor_state != 8)
                runner->state = 0;
            break;
        case 9:
            if (actor->actor_state != 1)
                runner->state = 0;
            break;
        case 10:
        case 11:
            if (actor->can_act() && !G8Unit_IsBusy(actor))
                G8Actor_ResetMotionMode(actor, 2);
            break;
        }
    }
}

#ifdef __cplusplus
}
#endif
