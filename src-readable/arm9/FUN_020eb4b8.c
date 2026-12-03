// FUN_020eb4b8 - readable. matched: src/arm9/FUN_020eb4b8.c
/* Static initializer thunk constructing the global object at 0x0211a210. */
#include "psz_upper_v6.h"

u32 StaticInit_GlobalObj0211a210(void)
{
    return Upper6_GlobalObj_Ctor(UPPER6_ADDR_U32(g_StaticObj0211a210));
}
