// FUN_020378c8 - readable. matched: src/arm9/FUN_020378c8.c
/* Run pre-update on a stage state machine, switch pending states if queued, and tick the active state. */
#include <psz_stage_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void StageStateMachine_UpdateV5(StageStateMachineCppV5 *machine)
{
    StageStateNodeCppV5 *active_node;

    machine->OnPreUpdate();
    if (machine->next_state) {
        active_node = machine->cur_state;
        active_node->OnExit();
        machine->cur_state->owner_ctx = 0;
        machine->cur_state = machine->next_state;
        machine->next_state = 0;
        machine->cur_state->owner_ctx = machine->owner_ctx;
        machine->cur_state->machine = machine;
        active_node = machine->cur_state;
        active_node->OnEnter();
    }
    active_node = machine->cur_state;
    active_node->OnUpdate();
}

#ifdef __cplusplus
}
#endif
