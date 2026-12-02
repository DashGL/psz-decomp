// FUN_02073c08 - readable. matched: src/arm9/FUN_02073c08.c
/* Return the mode associated with the most recently recorded network error. */
#include <psz_action_ui.h>

int NetSession_GetLastErrorMode(void)
{
    return g_NetSessionErrRead[0].last_error_mode;
}
