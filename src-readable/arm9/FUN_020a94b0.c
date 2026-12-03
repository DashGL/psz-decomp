// FUN_020a94b0 - readable. matched: src/arm9/FUN_020a94b0.c
/* Dispatch a field menu command ID (1..11) to its asynchronous task handler in the menu task queue. */
#include <psz_ui_v7.h>

s32 FieldMenu_DispatchAsyncCmd(void *menu_ctx, s32 cmd_id, s32 cmd_arg)
{
    s32 handled = 0;

    switch (cmd_id) {
    case 0:
        break;
    case 1:
        AsyncMenuTask_Enqueue(FIELD_MENU_TASK_PRIO, FieldMenu_CmdHandlerA, 0, cmd_arg);
        handled = 1;
        break;
    case 2:
        AsyncMenuTask_Enqueue(FIELD_MENU_TASK_PRIO, FieldMenu_CmdHandlerA, 1, cmd_arg);
        handled = 1;
        break;
    case 3:
        AsyncMenuTask_Enqueue(FIELD_MENU_TASK_PRIO, FieldMenu_CmdHandlerB, 0, cmd_arg);
        handled = 1;
        break;
    case 4:
        AsyncMenuTask_Enqueue(FIELD_MENU_TASK_PRIO, FieldMenu_CmdHandlerB, 1, cmd_arg);
        handled = 1;
        break;
    case 5:
        AsyncMenuTask_Enqueue(FIELD_MENU_TASK_PRIO, FieldMenu_CmdHandlerC, 0, 0);
        handled = 1;
        break;
    case 6:
        AsyncMenuTask_Enqueue(FIELD_MENU_TASK_PRIO, FieldMenu_CmdHandlerC, 1, 0);
        handled = 1;
        break;
    case 7:
        AsyncMenuTask_Enqueue(FIELD_MENU_TASK_PRIO, FieldMenu_CmdHandlerD, 0, 0);
        handled = 1;
        break;
    case 8:
        AsyncMenuTask_Enqueue(FIELD_MENU_TASK_PRIO, FieldMenu_CmdHandlerD, 1, 0);
        handled = 1;
        break;
    case 9:
        AsyncMenuTask_Enqueue(FIELD_MENU_TASK_PRIO, FieldMenu_CmdHandlerE, 0, 0);
        handled = 1;
        break;
    case 10:
        AsyncMenuTask_Enqueue(FIELD_MENU_TASK_PRIO, FieldMenu_CmdHandlerF, 0, 0);
        handled = 1;
        break;
    case 11:
        AsyncMenuTask_Enqueue(FIELD_MENU_TASK_PRIO, FieldMenu_CmdHandlerG, cmd_arg, 0);
        handled = 1;
        break;
    }
    return handled;
}
