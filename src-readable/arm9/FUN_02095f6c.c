// FUN_02095f6c - readable. matched: src/arm9/FUN_02095f6c.c
/* Clear UI menu flag slot 4 in the global menu flag bank. */
#include <psz_msg_ui.h>

void UiMenuFlags_ClearSlot4(void)
{
    g_UiMenuFlagBank.flags[4] = 0;
}
