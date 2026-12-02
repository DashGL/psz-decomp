// FUN_02084354 - readable. matched: src/arm9/FUN_02084354.c
/* Deleting destructor for AreaCamera; releases base state, frees cam, and returns cam. */
#include <psz_save.h>

AreaCamera *AreaCamera_Delete(AreaCamera *cam)
{
    AreaCamera_ReleaseBase(cam);
    psz_delete(cam);
    return cam;
}
