// FUN_02077334 - readable. matched: src/arm9/FUN_02077334.c
/* Allocate and construct a 104-byte FieldChestObj from its spawn argument. */
#include <psz_gameplay_v4.h>

void *FieldChestObj_Create(void *init_arg)
{
    void *mem = psz_new(FIELD_CHEST_OBJ_SIZE);

    if (mem)
        mem = Gp4_FieldChestCtor(mem, init_arg);
    return mem;
}
