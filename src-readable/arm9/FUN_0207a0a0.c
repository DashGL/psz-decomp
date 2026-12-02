// FUN_0207a0a0 - readable. matched: src/arm9/FUN_0207a0a0.c
/* Return whether network session mode 14 is active and the host is ready. */
#include <psz_menu_sys.h>

int TechCast_IsMode14Active(void)
{
    if (TechNet_IsSessionActive() && TechMode_GetState()->active_mode == TECH_MODE_ACTIVE_ID && TechNet_IsHostReady())
        return 1;
    return 0;
}
