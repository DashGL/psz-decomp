// FUN_02095f30 - readable. matched: src/arm9/FUN_02095f30.c
/* Clear UI menu flag slot 6 in the global menu flag bank. */
#include <psz_msg_ui.h>

void UiMenuFlags_ClearSlot6(void)
{
    g_UiMenuFlagBank.flags[6] = 0;
}
