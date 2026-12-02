// FUN_02095f24 - readable. matched: src/arm9/FUN_02095f24.c
/* Clear UI menu flag slot 7 in the global menu flag bank. */
#include <psz_msg_ui.h>

void UiMenuFlags_ClearSlot7(void)
{
    g_UiMenuFlagBank.flags[7] = 0;
}
