// FUN_02073f2c - readable. matched: src/arm9/FUN_02073f2c.c
/* Return 1 when the active Wi-Fi session is in an error or disconnect state. */
#include <psz_action_ui.h>

int NetSession_HasWifiError(void)
{
    if (NetSession_GetWifiErrorState() != -1)
        return 1;
    return 0;
}
