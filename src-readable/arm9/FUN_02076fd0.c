// FUN_02076fd0 - readable. matched: src/arm9/FUN_02076fd0.c
/* Allocate and construct a 96-byte FieldGateObj from its spawn argument. */
#include <psz_gameplay_v4.h>

void *FieldGateObj_Create(void *init_arg)
{
    void *mem = psz_new(FIELD_GATE_OBJ_SIZE);

    if (mem)
        mem = Gp4_FieldGateCtor(mem, init_arg);
    return mem;
}
