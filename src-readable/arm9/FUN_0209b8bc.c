// FUN_0209b8bc - readable. matched: src/arm9/FUN_0209b8bc.c
/* Return the network synchronization parameter word of a StageTrapObj. */
#include <psz_world_fx.h>

u32 StageTrapObj_GetSyncParam(StageTrapObj *trap_obj)
{
    return trap_obj->sync_param;
}
