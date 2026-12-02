// FUN_02086e3c - readable. matched: src/arm9/FUN_02086e3c.c
/* Return the global SaveMgr singleton pointer. */
#include <psz_save.h>

extern SaveMgr *g_SaveMgr;

SaveMgr *SaveMgr_GetInstance(void)
{
    return g_SaveMgr;
}
