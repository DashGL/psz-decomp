// FUN_020e1eec - readable. matched: src/arm9/FUN_020e1eec.c
/* Stop NAS authentication, release its work buffer, and clear the login handle. */
#include "psz_upper_v6.h"

void DwcLogin_Shutdown(void)
{
    if (g_DwcLoginGlobalsAlt.ctrl->auth_work) {
        Upper6_DwcNas_Stop();
        Upper6_DwcNas_Cleanup();
        Upper6_DwcMem_Free(DWC_MEM_TYPE_LOGIN, g_DwcLoginGlobalsAlt.ctrl->auth_work, 0);
        g_DwcLoginGlobalsAlt.ctrl->auth_work = 0;
    }
    g_DwcLoginGlobalsAlt.ctrl = 0;
}
