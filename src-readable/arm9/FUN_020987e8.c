// FUN_020987e8 - readable. matched: src/arm9/FUN_020987e8.c
/* Start NPC movement along the requested heading yaw when the actor is ready and not already moving. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

void NpcCmd_StartMove(NpcCmdHandle *cmd, s16 move_yaw)
{
    NpcCombatActor *actor = UIV7_AS_PTR(NpcCombatActor, FieldActor_FindById(cmd->actor_id));

    if (actor && !NpcActor_IsDisabled(actor) && actor->is_action_ready() && !NpcActor_IsMoving(actor)) {
        actor->move_yaw = move_yaw;
        NpcActor_BeginMove(actor);
        cmd->cmd_state = NPC_CMD_STATE_MOVE;
    }
}

#ifdef __cplusplus
}
#endif
