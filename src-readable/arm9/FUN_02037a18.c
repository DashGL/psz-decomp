// FUN_02037a18 - readable. matched: src/arm9/FUN_02037a18.c
/* Destroy a LandModelHolder by releasing its spawned land model and returning holder. */
#include <psz_resmgr.h>

LandModelHolder *LandModelHolder_Dtor(LandModelHolder *holder)
{
    LandModelHolder_Release(holder);
    return holder;
}
