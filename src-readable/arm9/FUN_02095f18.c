// FUN_02095f18 - readable. matched: src/arm9/FUN_02095f18.c
/* Clear UI menu flag slot 8 in the global menu flag bank. */
#include <psz_msg_ui.h>

void UiMenuFlags_ClearSlot8(void)
{
    g_UiMenuFlagBank.flags[8] = 0;
}
