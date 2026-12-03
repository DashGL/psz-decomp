// FUN_020eb828 - readable. matched: src/arm9/FUN_020eb828.c
/* Static initializer thunk clearing the global field chat slot buffer. */
#include "psz_upper_v1.h"

u32 StaticInit_FieldChatSlot(void)
{
    return FieldChatSlot_Clear(g_StaticFieldChatSlot);
}
