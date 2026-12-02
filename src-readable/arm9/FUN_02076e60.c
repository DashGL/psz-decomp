// FUN_02076e60 - readable. matched: src/arm9/FUN_02076e60.c
/* Allocate and construct a 52-byte FieldWarpObj from its spawn argument. */
#include <psz_gameplay_v4.h>

void *FieldWarpObj_Create(void *init_arg)
{
    void *mem = psz_new(FIELD_WARP_OBJ_SIZE);

    if (mem)
        mem = Gp4_FieldWarpCtor(mem, init_arg);
    return mem;
}
