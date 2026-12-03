// FUN_0209882c - readable. matched: src/arm9/FUN_0209882c.c
/* Stop the NPC actor's active action when ready and reset the command state to idle. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

void NpcCmd_StopAction(void *cmd_raw)
{
    NpcCmdHandle *cmd = UIV7_AS_PTR(NpcCmdHandle, cmd_raw);
    NpcCombatActor *actor = UIV7_AS_PTR(NpcCombatActor, FieldActor_FindById(cmd->actor_id));

    if (actor && !NpcActor_IsDisabled(actor) && actor->is_action_ready()) {
        NpcActor_StopAction(actor);
        cmd->cmd_state = 0;
    }
}

#ifdef __cplusplus
}
#endif
