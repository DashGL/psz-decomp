// FUN_02037a04 - readable. matched: src/arm9/FUN_02037a04.c
/* Deleting wrapper freeing a LandModelHolder via psz_delete and returning it. */
#include <psz_resmgr.h>

LandModelHolder *LandModelHolder_Delete(LandModelHolder *holder)
{
    psz_delete(holder);
    return holder;
}
