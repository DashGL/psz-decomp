// FUN_02088680 - readable. matched: src/arm9/FUN_02088680.c
/* Forward a stage object pointer to the shared target dispatch handler. */
#include <psz_net_ext.h>

void StageObjHook_ForwardDispatch(void *stage_obj)
{
    StageObjTarget_Dispatch(stage_obj);
}
