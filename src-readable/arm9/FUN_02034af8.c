// FUN_02034af8 - readable. matched: src/arm9/FUN_02034af8.c
/* Default scene collision predicate that unconditionally returns 1. */
#include <psz_stage_col.h>

int SceneCol_AlwaysTrue(void)
{
    return 1;
}
