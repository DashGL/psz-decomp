// FUN_020c8684 - readable. matched: src/arm9/FUN_020c8684.c
/* Shut down GameSpy Core by closing its GT2 socket, freeing arrays, and clearing init state. */
#include "psz_upper_v2.h"

s32 GsCore_Shutdown(void)
{
    GsCoreState *core = GsCore_GetContext();
    if (!core->initialized)
        return GS_CORE_ERR_NOT_INIT;
    Gt2_CloseSocket(core->socket);
    GsArray_Free(core->task_array);
    GsArray_Free(core->conn_array);
    core->initialized = 0;
    return 0;
}
