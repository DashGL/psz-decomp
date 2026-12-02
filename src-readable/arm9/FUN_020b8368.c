// FUN_020b8368 - readable. matched: src/arm9/FUN_020b8368.c
/* Non-deleting destructor for StageObj39 delegating to the base destructor. */
#include <psz_engine_v2.h>

StageObj39 *StageObj39_Dtor(StageObj39 *obj)
{
    StageObjBase_Dtor(obj);
    return obj;
}
