// FUN_02073bfc - readable. matched: src/arm9/FUN_02073bfc.c
/* Return the most recently recorded network error code. */
#include <psz_action_ui.h>

int NetSession_GetLastErrorCode(void)
{
    return g_NetSessionErrRead[0].last_error_code;
}
