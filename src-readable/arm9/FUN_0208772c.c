// FUN_0208772c - readable. matched: src/arm9/FUN_0208772c.c
/* Return the lazily allocated SaveBufMgrObj singleton pointer. */
#include <psz_save.h>

extern SaveBufState g_SaveBufStateWords;

SaveBufMgrObj *SaveBufMgr_GetObject(void)
{
    return g_SaveBufStateWords.obj;
}
