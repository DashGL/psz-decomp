// FUN_020332d0 - readable. matched: src/arm9/FUN_020332d0.c
/* Drain queued stage commands and invoke mode-filtered member handlers on the receiver. */
#include <psz_stage_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void StageCmdQueue_DispatchV5(void *cmd_queue, StageCmdReceiverCppV5 *receiver)
{
    u32 active_mask = 0;
    s32 cur_state = GameStateManager_GetInstance()->curr_state;
    StageCmdMsgV5 *msg;

    if (cur_state == STAGE_CMD_MODE_FIELD)
        active_mask |= 1;
    if (cur_state == STAGE_CMD_MODE_CITY)
        active_mask |= 2;

    for (;;) {
        msg = (StageCmdMsgV5 *)StageCmdQueue_PopV5(cmd_queue);
        if (!msg)
            break;
        {
            s32 cmd_id = msg->cmd_id;
            if (cmd_id < 0 || cmd_id >= STAGE_CMD_TABLE_COUNT)
                continue;
            {
                const StageCmdDispatchEntryV5 *entry = &g_StageCmdDispatchTableV5[cmd_id];
                if ((entry->mode_mask & active_mask) && entry->handler)
                    (receiver->*(entry->handler))(msg);
            }
        }
    }
}

#ifdef __cplusplus
}
#endif
