// FUN_020b8338 - readable. matched: src/arm9/FUN_020b8338.c
/* Allocate and construct a 48-byte StageObj39 instance. */
#include <psz_engine_v2.h>

StageObj39 *StageObj39_Create(void *init_arg)
{
    StageObj39 *obj = psz_new(STAGE_OBJ39_SIZE);

    if (obj)
        obj = StageObj39_Ctor(obj, init_arg);
    return obj;
}
