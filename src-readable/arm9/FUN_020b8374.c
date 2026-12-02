// FUN_020b8374 - readable. matched: src/arm9/FUN_020b8374.c
/* Deleting destructor for StageObj39 running base teardown and freeing memory. */
#include <psz_engine_v2.h>

StageObj39 *StageObj39_Delete(StageObj39 *obj)
{
    StageObjBase_Dtor(obj);
    psz_delete(obj);
    return obj;
}
