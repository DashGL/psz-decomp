// FUN_02095f3c - readable. matched: src/arm9/FUN_02095f3c.c
/* Clear UI menu flag slot 5 in the global menu flag bank. */
#include <psz_msg_ui.h>

void UiMenuFlags_ClearSlot5(void)
{
    g_UiMenuFlagBank.flags[5] = 0;
}
