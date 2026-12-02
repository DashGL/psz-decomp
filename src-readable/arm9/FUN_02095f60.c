// FUN_02095f60 - readable. matched: src/arm9/FUN_02095f60.c
/* Clear UI menu flag slot 2 in the global menu flag bank. */
#include <psz_msg_ui.h>

void UiMenuFlags_ClearSlot2(void)
{
    g_UiMenuFlagBank.flags[2] = 0;
}
