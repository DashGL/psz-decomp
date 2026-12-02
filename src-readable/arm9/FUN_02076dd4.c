// FUN_02076dd4 - readable. matched: src/arm9/FUN_02076dd4.c
/* Allocate and construct a 52-byte FieldMarkerObj from its spawn argument. */
#include <psz_gameplay_v4.h>

void *FieldMarkerObj_Create(void *init_arg)
{
    void *mem = psz_new(FIELD_MARKER_OBJ_SIZE);

    if (mem)
        mem = Gp4_FieldMarkerCtor(mem, init_arg);
    return mem;
}
