// FUN_02098aa4 - readable. matched: src/arm9/FUN_02098aa4.c
/* Execute an NPC modifier action immediately when ready, or queue the action for later execution. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

void NpcCmd_UseAction(NpcCmdHandle *cmd, s32 action_id, s32 immediate)
{
    NpcCombatActor *actor = UIV7_AS_PTR(NpcCombatActor, FieldActor_FindById(cmd->actor_id));

    if (actor) {
        if (immediate) {
            if (!NpcActor_IsDisabled(actor) && actor->is_action_ready()) {
                NpcActor_SendModifierAction(actor, action_id);
                cmd->cmd_state = NPC_CMD_STATE_USE_ACTION;
            }
        } else
            NpcActor_QueueAction(actor, action_id);
    }
}

#ifdef __cplusplus
}
#endif
