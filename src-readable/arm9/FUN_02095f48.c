// FUN_02095f48 - readable. matched: src/arm9/FUN_02095f48.c
/* Clear UI menu flag slot 9 in the global menu flag bank. */
#include <psz_msg_ui.h>

void UiMenuFlags_ClearSlot9(void)
{
    g_UiMenuFlagBank.flags[9] = 0;
}
