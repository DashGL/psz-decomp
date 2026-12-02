// FUN_020889f0 - readable. matched: src/arm9/FUN_020889f0.c
/* Allocate and construct a 96-byte stage object instance with its initialization argument. */
#include <psz_net_ext.h>

void *StageObj96_Create(void *init_arg)
{
    void *instance = psz_new(STAGE_OBJ_96_SIZE);

    if (instance)
        instance = StageObj96_Ctor(instance, init_arg);
    return instance;
}
