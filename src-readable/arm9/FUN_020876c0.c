// FUN_020876c0 - readable. matched: src/arm9/FUN_020876c0.c
/* Release all active save buffer slots during SaveBufMgr shutdown. */
#include <psz_save.h>

void SaveBufMgr_Shutdown(void *ctx)
{
    SaveBufMgr_FreeSlots();
}
