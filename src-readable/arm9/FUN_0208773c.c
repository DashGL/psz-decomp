// FUN_0208773c - readable. matched: src/arm9/FUN_0208773c.c
/* Deleting destructor for SaveBufMgrObj; frees mgr_obj and returns it. */
#include <psz_save.h>

SaveBufMgrObj *SaveBufMgr_DeleteObject(SaveBufMgrObj *mgr_obj)
{
    psz_delete(mgr_obj);
    return mgr_obj;
}
