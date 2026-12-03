// FUN_02098a54 - readable. matched: src/arm9/FUN_02098a54.c
/* Finish or cancel an NPC's active attack if ready or currently flagged in an active attack state. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

void NpcCmd_CancelOrFinishAttack(NpcCmdHandle *cmd)
{
    NpcCombatActor *actor = UIV7_AS_PTR(NpcCombatActor, FieldActor_FindById(cmd->actor_id));

    if (actor && !NpcActor_IsDisabled(actor)) {
        if (actor->is_action_ready() || UIV7_ENUM_BIT(actor->state_flags, NPC_FLAG_ATTACK_ACTIVE)) {
            NpcActor_FinishAttack(actor, actor->weapon_slot);
            cmd->cmd_state = 0;
        }
    }
}

#ifdef __cplusplus
}
#endif
