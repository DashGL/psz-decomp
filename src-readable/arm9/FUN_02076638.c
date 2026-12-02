// FUN_02076638 - readable. matched: src/arm9/FUN_02076638.c
/* Allocate and construct a 120-byte FieldSwitchObj from its spawn argument. */
#include <psz_gameplay_v4.h>

void *FieldSwitchObj_Create(void *init_arg)
{
    void *mem = psz_new(FIELD_SWITCH_OBJ_SIZE);

    if (mem)
        mem = Gp4_FieldSwitchCtor(mem, init_arg);
    return mem;
}
