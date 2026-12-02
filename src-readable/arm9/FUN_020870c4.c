// FUN_020870c4 - readable. matched: src/arm9/FUN_020870c4.c
// Return the address of the subobject at offset +0x3c from an object base pointer.
#include <psz_types.h>

#define SUBOBJECT_OFFSET 0x3c

s32 FUN_020870c4(s32 base_addr)
{
    return base_addr + SUBOBJECT_OFFSET;
}
