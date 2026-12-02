// FUN_02088688 - readable. matched: src/arm9/FUN_02088688.c
/* Allocate and construct a 92-byte stage object instance with its initialization argument. */
#include <psz_net_ext.h>

void *StageObj92_Create(void *init_arg)
{
    void *instance = psz_new(STAGE_OBJ_92_SIZE);

    if (instance)
        instance = StageObj92_Ctor(instance, init_arg);
    return instance;
}
