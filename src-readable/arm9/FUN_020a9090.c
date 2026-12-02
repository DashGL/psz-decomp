// FUN_020a9090 - readable. matched: src/arm9/FUN_020a9090.c
/* Release a field timer object allocation and return its pointer. */
#include <psz_hud_sys.h>

void *FieldTimerObj_Delete(void *timer_obj)
{
    psz_delete(timer_obj);
    return timer_obj;
}
