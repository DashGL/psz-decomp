// FUN_02037a10 - readable. matched: src/arm9/FUN_02037a10.c
/* Construct an empty LandModelHolder with a null model pointer. */
#include <psz_resmgr.h>

LandModelHolder *LandModelHolder_Ctor(LandModelHolder *holder)
{
    holder->model = 0;
    return holder;
}
