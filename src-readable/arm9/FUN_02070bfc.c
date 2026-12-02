// FUN_02070bfc - readable. matched: src/arm9/FUN_02070bfc.c
/* Read the global action-UI counter word. */
#include <psz_action_ui.h>

int ActionUi_GetGlobalCounter(void)
{
    return g_ActionUiCounter[0];
}
