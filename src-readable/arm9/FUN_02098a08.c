// FUN_02098a08 - readable. matched: src/arm9/FUN_02098a08.c
/* Dispatch an NPC attack combo command (5..7) through the combo handler table when the actor is ready. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

void NpcCmd_DispatchAttackCombo(NpcCmdHandle *cmd, s32 unused_arg, s32 combo_cmd)
{
    NpcCombatActor *actor = UIV7_AS_PTR(NpcCombatActor, FieldActor_FindById(cmd->actor_id));

    if (actor && !NpcActor_IsDisabled(actor) && actor->is_action_ready()) {
        if (combo_cmd >= NPC_CMD_COMBO_MIN && combo_cmd <= NPC_CMD_COMBO_MAX) {
            g_NpcAttackComboTable[combo_cmd - NPC_CMD_COMBO_MIN](actor, actor->weapon_slot);
            cmd->cmd_state = combo_cmd;
        }
    }
}

#ifdef __cplusplus
}
#endif
