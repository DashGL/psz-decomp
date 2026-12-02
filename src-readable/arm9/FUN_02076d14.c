// FUN_02076d14 - readable. matched: src/arm9/FUN_02076d14.c
/* Return a stage portal's flag pointer when selector is 0, or NULL otherwise. */
#include <psz_action_ui.h>

void *StagePortalObj_GetFlagPtr(StagePortalObj *portal, int selector)
{
    if (selector == 0)
        return portal->flag_ptr;
    return 0;
}
