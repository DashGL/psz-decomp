// FUN_020eb948 - readable. matched: src/arm9/FUN_020eb948.c
/* Static initializer thunk clearing the global tag message slot. */
#include "psz_upper_v1.h"

u32 StaticInit_TagMessageSlot(void)
{
    return TagMessageSlot_Clear(g_StaticTagMessageSlot);
}
