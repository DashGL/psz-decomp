// FUN_02095f54 - readable. matched: src/arm9/FUN_02095f54.c
/* Clear UI menu flag slot 3 in the global menu flag bank. */
#include <psz_msg_ui.h>

void UiMenuFlags_ClearSlot3(void)
{
    g_UiMenuFlagBank.flags[3] = 0;
}
