// FUN_020346e8 - readable. matched: src/arm9/FUN_020346e8.c
/* Free a stage camera object via the core allocator and return its original pointer. */
#include <psz_stage_col.h>

void *StageCamera_DeleteSelf(void *camera)
{
    psz_delete(camera);
    return camera;
}
