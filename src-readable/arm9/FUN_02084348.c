// FUN_02084348 - readable. matched: src/arm9/FUN_02084348.c
/* Non-deleting destructor for AreaCamera; releases base camera state and returns cam. */
#include <psz_save.h>

AreaCamera *AreaCamera_Dtor(AreaCamera *cam)
{
    AreaCamera_ReleaseBase(cam);
    return cam;
}
